import cv2
from core import net_mdns
from core import cam_receiver
from core import det_model
from core import ui_overlay

WINDOW_NAME = "MISA CAM"
QUIT_KEY = "q"


def quit_requested():
    return cv2.waitKey(1) & 0xFF == ord(QUIT_KEY)


class MisaViewer:
    def __init__(self):
        self._cam = cam_receiver.CamReceiver()
        self._detector = det_model.AircraftDetector()
        self._fps_meter = ui_overlay.FpsMeter()

    def start(self):
        self._cam.start()

    def step(self):
        image = self._cam.get_latest_image()
        if image is not None:
            cv2.imshow(WINDOW_NAME, self._handle_frame(image))

    def _handle_frame(self, image):
        detections = self._detector.detect(image)
        self._fps_meter.tick()
        det_model.draw_detections(image, detections)
        ui_overlay.draw_status(image, self._status_lines(detections))
        return image

    def _status_lines(self, detections):
        return [
            f"CAM {self._cam.get_fps():.1f} fps | DET {self._fps_meter.fps:.1f} fps",
            f"Aircraft: {len(detections)}",
        ]


def main():
    zc, info = net_mdns.start_mdns()

    try:
        viewer = MisaViewer()
        viewer.start()
        while not quit_requested():
            viewer.step()

    finally:
        cv2.destroyAllWindows()
        net_mdns.stop_mdns(zc, info)

if __name__ == "__main__":
    main()
