from fastapi import FastAPI
from fastapi.staticfiles import StaticFiles
from pathlib import Path    
import threading
import uvicorn


class DashboardServer:
    _HOST = "127.0.0.1"
    _PORT = 8080

    _STATIC_FOLDER = Path(__file__).parent / "static"

    def __init__(self, updates_server):
        self._updates_server = updates_server
        self._app = FastAPI()
        self._app.add_api_route("/status", self._get_status)
        self._app.mount("/", StaticFiles(directory=self._STATIC_FOLDER, html=True))

    def _get_status(self):
        return {"hardware": self._updates_server.get_last_update()}
    
    def _run(self):
        uvicorn.run(self._app, host=self._HOST, port=self._PORT, log_level="warning")

    def start(self):
        thread = threading.Thread(target=self._run, daemon=True)
        thread.start()