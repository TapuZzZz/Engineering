import cv2

class LiveFrame:
    def __init__(self):
        self._jpeg = None

    def update(self, img):
        success, buffer = cv2.imencode(".jpg", img)
        if success:
            self._jpeg = buffer.tobytes()

    def get_jpeg(self):
        return self._jpeg