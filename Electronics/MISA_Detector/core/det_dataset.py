from datetime import datetime
from pathlib import Path
import cv2
from core import det_settings


PROJECT_ROOT = Path(__file__).resolve().parent.parent

def get_dataset_dir():
    dataset_dir = PROJECT_ROOT / det_settings.DATASET_DIR_NAME
    dataset_dir.mkdir(parents=True, exist_ok=True)
    return dataset_dir

def create_image_name():
    return datetime.now().strftime("%Y%m%d_%H%M%S_%f") + ".jpg"

def save_image(image):
    image_path = get_dataset_dir() / create_image_name()
    is_saved = cv2.imwrite(str(image_path), image)

    if not is_saved:
        print(f"[DATASET] Failed to save {image_path.name}")
        return

    print(f"[DATASET] Saved {image_path.name}")