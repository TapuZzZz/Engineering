from ultralytics import YOLO


class PersonDetector:
    _MODEL_PATH = "yolo26n.pt"
    _PERSON_CLASS = 0
    _MIN_CONFIDENCE = 0.5

    def __init__(self):
        self._model = YOLO(self._MODEL_PATH)

    def detect(self, image):
        results = self._model(image, classes=[self._PERSON_CLASS], conf=self._MIN_CONFIDENCE, verbose=False)
        return results[0]

    def draw(self, result):
        return result.plot()