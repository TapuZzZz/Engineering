from fastapi import FastAPI
from fastapi.staticfiles import StaticFiles
from fastapi.responses import StreamingResponse
from pathlib import Path    
import threading
import uvicorn
import time


class DashboardServer:
    _HOST = "127.0.0.1"
    _PORT = 8080

    _STATIC_FOLDER = Path(__file__).parent / "static"
    _IMAGES_FOLDER = Path(__file__).parents[2] / "data" / "images"

    def __init__(self, updates_server, live_frame):
        self._updates_server = updates_server
        self._live_frame = live_frame
        self._IMAGES_FOLDER.mkdir(parents=True, exist_ok=True)

        self._app = FastAPI()
        self._app.add_api_route("/status", self._get_status)
        self._app.add_api_route("/live", self._get_live)
        self._app.add_api_route("/save", self._save_image, methods=["POST"])
        self._app.mount("/", StaticFiles(directory=self._STATIC_FOLDER, html=True))

    def _get_status(self):
        return {"hardware": self._updates_server.get_last_update()}

    def _get_live(self):
        media_type = "multipart/x-mixed-replace; boundary=frame"
        return StreamingResponse(self._stream_frames(), media_type=media_type)

    def _stream_frames(self):
        last_jpeg = None
        while True:
            time.sleep(0.01)
            jpeg = self._live_frame.get_jpeg()

            if jpeg is not None and jpeg is not last_jpeg:
                last_jpeg = jpeg
                yield self._build_part(jpeg)

    def _build_part(self, jpeg):
        header = b"--frame\r\nContent-Type: image/jpeg\r\n\r\n"
        return header + jpeg + b"\r\n"

    def _save_image(self):
        jpeg = self._live_frame.get_jpeg()
        if jpeg is None:
            return {"saved": None}

        file_name = f"misa_{int(time.time() * 1000)}.jpg"
        (self._IMAGES_FOLDER / file_name).write_bytes(jpeg)
        return {"saved": file_name}

    def _run(self):
        uvicorn.run(self._app, host=self._HOST, port=self._PORT, log_level="warning")

    def start(self):
        thread = threading.Thread(target=self._run, daemon=True)
        thread.start()