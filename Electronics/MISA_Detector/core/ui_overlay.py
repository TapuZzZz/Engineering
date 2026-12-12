import time
import cv2
from core import det_settings as ds


def draw_crosshair(image):
    image_height, image_width = image.shape[:2]
    center_x, center_y = image_width // 2, image_height // 2
    cv2.line(image, (center_x - ds.CROSSHAIR_SIZE, center_y), (center_x + ds.CROSSHAIR_SIZE, center_y), ds.OVERLAY_COLOR, 1)
    cv2.line(image, (center_x, center_y - ds.CROSSHAIR_SIZE), (center_x, center_y + ds.CROSSHAIR_SIZE), ds.OVERLAY_COLOR, 1)

def draw_status(image, lines):
    for index, line in enumerate(lines):
        line_y = ds.STATUS_MARGIN + (index + 1) * ds.STATUS_LINE_HEIGHT
        cv2.putText(image, line, (ds.STATUS_MARGIN, line_y), cv2.FONT_HERSHEY_SIMPLEX, ds.OVERLAY_FONT_SCALE, ds.OVERLAY_COLOR, 1)


class FpsMeter:
    def __init__(self):
        self.fps = 0.0
        self._frame_count = 0
        self._window_start = time.monotonic()

    def tick(self):
        self._frame_count += 1
        now = time.monotonic()
        elapsed = now - self._window_start
        if elapsed >= ds.FPS_WINDOW_S:
            self.fps = self._frame_count / elapsed
            self._frame_count = 0
            self._window_start = now