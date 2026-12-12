from pathlib import Path

# ---- Model ----
PROJECT_DIR = Path(__file__).resolve().parent.parent
MODEL_PATH = PROJECT_DIR / "runs" / "aircraft_747_f22" / "weights" / "best.pt"

# ---- Inference ----
IMAGE_SIZE = 1024
CONFIDENCE_THRESHOLD = 0.4
USE_HALF_PRECISION = True

# ---- Drawing ----
BOX_COLOR = (0, 255, 0)
BOX_THICKNESS = 2
FONT_SCALE = 0.7
LABEL_OFFSET_Y = 8

# ---- Target Filter ----
CONFIRM_FRAMES = 5
LOST_TARGET_TIMEOUT_S = 1.0

# ---- Overlay ----
OVERLAY_COLOR = (0, 255, 255)
OVERLAY_FONT_SCALE = 0.5
STATUS_MARGIN = 10
STATUS_LINE_HEIGHT = 20
CROSSHAIR_SIZE = 12
FPS_WINDOW_S = 1.0
