from pathlib import Path
from ultralytics import YOLO


class AirplaneDetector:
    _MODEL_PATH = Path(__file__).parent / "AirplaneDetectionModel.pt"
    _MIN_CONFIDENCE = 0.7

    def __init__(self):
        self._model = YOLO(self._MODEL_PATH)

    def detect(self, img):
        results = self._model.predict(img, conf=self._MIN_CONFIDENCE, verbose=False)
        return results[0]
    
    def draw(self, result):
        return result.plot()