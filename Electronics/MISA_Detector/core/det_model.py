from dataclasses import dataclass
import cv2
import numpy as np
import torch
from ultralytics import YOLO
from core import det_settings as ds


@dataclass
class Detection:
    name: str
    confidence: float
    x1: int
    y1: int
    x2: int
    y2: int

def select_device():
    if torch.cuda.is_available():
        return "cuda"
    if torch.backends.mps.is_available():
        return "mps"
    return "cpu"

def parse_boxes(result, class_names):
    detections = []
    for box, confidence, class_id in zip(result.boxes.xyxy.tolist(), result.boxes.conf.tolist(), result.boxes.cls.tolist()):
        x1, y1, x2, y2 = map(int, box)
        detections.append(Detection(class_names[int(class_id)], confidence, x1, y1, x2, y2))
    return detections

def select_target(detections):
    if not detections:
        return None
    return max(detections, key=lambda detection: detection.confidence)

def box_center(detection):
    return (detection.x1 + detection.x2) // 2, (detection.y1 + detection.y2) // 2

def draw_detection(image, detection):
    label = f"{detection.name} {detection.confidence:.2f}"
    label_y = max(detection.y1 - ds.LABEL_OFFSET_Y, ds.LABEL_OFFSET_Y * 2)
    cv2.rectangle(image, (detection.x1, detection.y1), (detection.x2, detection.y2), ds.BOX_COLOR, ds.BOX_THICKNESS)
    cv2.putText(image, label, (detection.x1, label_y), cv2.FONT_HERSHEY_SIMPLEX, ds.FONT_SCALE, ds.BOX_COLOR, ds.BOX_THICKNESS)

def draw_detections(image, detections):
    for detection in detections:
        draw_detection(image, detection)


class AircraftDetector:
    def __init__(self):
        self._device = select_device()
        self._model = YOLO(str(ds.MODEL_PATH))
        print(f"[DET] Model loaded on {self._device}: {ds.MODEL_PATH.name}")
        self._warm_up()

    def detect(self, image):
        use_half = ds.USE_HALF_PRECISION and self._device == "cuda"
        results = self._model.predict(image, imgsz=ds.IMAGE_SIZE, conf=ds.CONFIDENCE_THRESHOLD, device=self._device, half=use_half, verbose=False)
        return parse_boxes(results[0], self._model.names)

    def _warm_up(self):
        blank_image = np.zeros((ds.IMAGE_SIZE, ds.IMAGE_SIZE, 3), dtype=np.uint8)
        self.detect(blank_image)
