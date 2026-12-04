#!/usr/bin/env python3
"""
화이팅 팀 - C 프로그램 웹 시연용 연결 서버  (Mac / Windows 공용)
  C로 만든 app을 그대로 실행하고, 브라우저와 입출력을 주고받는다.
  (C 코드는 수정하지 않음 / Python 기본 라이브러리만 사용)

실행:  python3 server.py --build      ← 최종본을 gcc로 컴파일한 뒤 서버 실행
       python3 server.py [app 경로]   ← 이미 컴파일된 app으로 실행
접속:  http://localhost:8000
"""
import codecs, json, os, queue, subprocess, sys, threading, webbrowser
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

IS_WIN = os.name == "nt"
USE_PIPE = IS_WIN or os.environ.get("FORCE_PIPE") == "1"   # Windows는 파이프 방식, Mac은 가상 터미널(pty)
if not USE_PIPE:
    import pty, signal, termios

import unicodedata

HERE = os.path.dirname(os.path.abspath(__file__))
EXE = "app.exe" if IS_WIN else "app"
PORT = 8000


def _nfc(name):
    return unicodedata.normalize("NFC", name)


def find_src_dir():
    """'버전기록/최종본' 폴더 찾기.
    맥에서 압축한 한글 폴더 이름은 Windows에서 풀면 글자 코드가 달라질 수 있어서(NFD),
    이름을 정규화해서 비교하고, 그래도 없으면 main.c·func.c가 있는 폴더를 찾는다."""
    parent = os.path.dirname(HERE)
    found = []
    for root, dirs, files in os.walk(parent):
        if root[len(parent):].count(os.sep) >= 3:
            dirs[:] = []
            continue
        if "main.c" in files and "func.c" in files:
            found.append(root)
    for root in found:                                   # 1순위: 이름이 '최종본'인 폴더
        if _nfc(os.path.basename(root)) == "최종본":
            return root
    return found[0] if found else os.path.join(parent, "버전기록", "최종본")


SRC_DIR = find_src_dir()


def find_app():
    """미리 만들어 둔 실행 파일 찾기: 최종본 폴더 → 웹시연 폴더"""
    for d in (SRC_DIR, HERE):
        path = os.path.join(d, EXE)
        if os.path.isfile(path):
            return path
    return None


def build():
    """최종본 C 코드를 gcc로 컴파일. web_unbuffered.c는 출력 버퍼를 끄는 작은 파일(웹 연결용)."""
    out = os.path.join(SRC_DIR, EXE)
    cmd = ["gcc", os.path.join(SRC_DIR, "main.c"), os.path.join(SRC_DIR, "func.c"),
           os.path.join(HERE, "web_unbuffered.c"), "-o", out]
    print("▶ 최종본 컴파일 중...")
    try:
        r = subprocess.run(cmd)
    except FileNotFoundError:
        app = find_app()                 # gcc가 없으면 미리 만들어 둔 실행 파일 사용
        if app:
            print(f"gcc가 없어서 미리 만들어 둔 실행 파일로 실행합니다: {app}")
            return app
        sys.exit(f"gcc도 없고 미리 만든 {EXE}도 찾지 못했습니다.\n"
                 f"'{EXE}'를 이 폴더({HERE})에 복사한 뒤 다시 실행하세요.")
    if r.returncode != 0:
        sys.exit("컴파일 실패")
    return out


class Program:
    """app 프로세스 하나를 실행하고 출력을 모아 둔다."""

    def __init__(self, app):
        self.app = app
        self.lock = threading.Lock()
        self.listeners = []          # 연결된 브라우저마다 queue 하나
        self.history = []            # 새로고침해도 화면을 복원하기 위한 출력 기록
        self.proc = None
        self.fd = None
        self.gen = 0                 # 다시 시작할 때마다 1 증가 (이전 프로그램의 출력은 무시)

    def start(self):
        with self.lock:
            self.history = []
        cwd = os.path.dirname(self.app)
        if USE_PIPE:
            flags = subprocess.CREATE_NO_WINDOW if IS_WIN else 0
            self.proc = subprocess.Popen([self.app], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                                         stderr=subprocess.STDOUT, cwd=cwd, creationflags=flags)
            reader = self.proc.stdout.read1
        else:
            master, slave = pty.openpty()
            attrs = termios.tcgetattr(slave)
            attrs[3] &= ~termios.ECHO            # 입력한 글자를 프로그램 쪽에서 다시 보여주지 않음
            attrs[1] &= ~termios.ONLCR           # 줄바꿈을 \r\n으로 바꾸지 않음 (\r은 카운트다운에만 쓰임)
            termios.tcsetattr(slave, termios.TCSANOW, attrs)
            self.proc = subprocess.Popen([self.app], stdin=slave, stdout=slave, stderr=slave,
                                         cwd=cwd, start_new_session=True)
            os.close(slave)
            self.fd = master
            reader = lambda n: os.read(master, n)
        self.gen += 1
        self._send({"type": "start"}, self.gen)
        threading.Thread(target=self._read, args=(reader, self.proc, self.gen), daemon=True).start()

    def _read(self, reader, proc, gen):
        dec = codecs.getincrementaldecoder("utf-8")("replace")   # 한글이 중간에 잘려도 안전
        carry = ""                                               # 조각 끝의 \r (뒤에 \n이 올 수 있음)
        while True:
            try:
                data = reader(4096)
            except (OSError, ValueError):
                break
            if not data:
                break
            text = carry + dec.decode(data)
            carry = ""
            if text.endswith("\r"):
                carry, text = "\r", text[:-1]
            text = text.replace("\r\n", "\n")    # Windows는 줄바꿈이 \r\n
            if text:
                self._send({"type": "output", "text": text}, gen)
        if carry:
            self._send({"type": "output", "text": carry}, gen)
        proc.wait()
        self._send({"type": "exit", "code": proc.returncode}, gen)

    def _send(self, event, gen):
        with self.lock:
            if gen != self.gen:          # 이미 다시 시작된 이전 프로그램
                return
            if event["type"] == "output":
                self.history.append(event["text"])
            for q in list(self.listeners):
                q.put(event)

    def running(self):
        return self.proc is not None and self.proc.poll() is None

    def write(self, text):
        if not self.running():
            return False
        data = (text + "\n").encode("utf-8")
        try:
            if USE_PIPE:
                self.proc.stdin.write(data)
                self.proc.stdin.flush()
            else:
                os.write(self.fd, data)
        except OSError:
            return False
        return True

    def restart(self):
        if self.running():
            if USE_PIPE:
                self.proc.kill()
            else:
                os.killpg(self.proc.pid, signal.SIGTERM)
            self.proc.wait()
        if not USE_PIPE:
            try:
                os.close(self.fd)
            except (OSError, TypeError):
                pass
        self.start()


program = None


class Handler(BaseHTTPRequestHandler):
    def log_message(self, *args):
        pass

    def _json(self, code, obj):
        body = json.dumps(obj, ensure_ascii=False).encode()
        self.send_response(code)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        pages = {"/": "index.html", "/index.html": "index.html", "/console": "console.html"}
        if self.path in pages:
            with open(os.path.join(HERE, pages[self.path]), "rb") as f:
                body = f.read()
            self.send_response(200)
            self.send_header("Content-Type", "text/html; charset=utf-8")
            self.send_header("Content-Length", str(len(body)))
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            self.wfile.write(body)
        elif self.path == "/stream":
            self._stream()
        else:
            self.send_error(404)

    def _stream(self):
        """Server-Sent Events: 프로그램 출력을 실시간으로 브라우저에 보낸다."""
        self.send_response(200)
        self.send_header("Content-Type", "text/event-stream; charset=utf-8")
        self.send_header("Cache-Control", "no-cache")
        self.end_headers()
        q = queue.Queue()
        with program.lock:
            q.put({"type": "history", "text": "".join(program.history), "running": program.running()})
            program.listeners.append(q)
        try:
            while True:
                try:
                    ev = q.get(timeout=15)
                    data = "data: " + json.dumps(ev, ensure_ascii=False) + "\n\n"
                except queue.Empty:
                    data = ": ping\n\n"
                self.wfile.write(data.encode())
                self.wfile.flush()
        except (BrokenPipeError, ConnectionResetError, ConnectionAbortedError):
            pass
        finally:
            with program.lock:
                program.listeners.remove(q)

    def do_POST(self):
        length = int(self.headers.get("Content-Length") or 0)
        try:
            body = json.loads(self.rfile.read(length) or b"{}")
        except ValueError:
            body = {}
        if self.path == "/input":
            ok = program.write(str(body.get("text", "")))
            self._json(200 if ok else 409, {"ok": ok})
        elif self.path == "/cancel":
            ok = program.write("0")            # 탈출 버튼: 0을 보내지만 화면에는 표시하지 않음
            self._json(200 if ok else 409, {"ok": ok})
        elif self.path == "/restart":
            program.restart()
            self._json(200, {"ok": True})
        else:
            self.send_error(404)


if __name__ == "__main__":
    args = sys.argv[1:]
    if "--build" in args:
        app = build()
    else:
        app = os.path.abspath(args[0]) if args and not args[0].startswith("--") else (find_app() or os.path.join(SRC_DIR, EXE))
    if not os.path.isfile(app):
        sys.exit(f"실행 파일이 없습니다: {app}\n'python server.py --build'로 실행하면 자동으로 컴파일합니다.")
    program = Program(app)
    program.start()
    print(f"시연 서버 실행 중 → http://127.0.0.1:{PORT}   (이 창을 닫으면 시연이 멈춥니다 / 종료: Ctrl+C)")
    if "--open" in args:
        threading.Timer(1.0, lambda: webbrowser.open(f"http://127.0.0.1:{PORT}")).start()
    ThreadingHTTPServer(("127.0.0.1", PORT), Handler).serve_forever()
