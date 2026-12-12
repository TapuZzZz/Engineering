from core import act_settings as acs


def pixel_error(center, size):
    return center - size / 2

def pixel_to_degrees(error_px, size, fov_deg):
    return error_px / size * fov_deg

def apply_dead_zone(error_deg):
    if abs(error_deg) < acs.DEAD_ZONE_DEG:
        return 0.0
    return error_deg

def clamp(value, low, high):
    return max(low, min(high, value))

def axis_correction(center, size, fov_deg, direction):
    error_deg = pixel_to_degrees(pixel_error(center, size), size, fov_deg)
    step = direction * acs.TRACK_GAIN * apply_dead_zone(error_deg)
    return clamp(step, -acs.MAX_STEP_DEG, acs.MAX_STEP_DEG)

def target_mode(class_name):
    return acs.CLASS_MODES.get(class_name, acs.MODE_NONE)


class ServoTracker:
    def __init__(self):
        self.pan = acs.HOME_PAN
        self.tilt = acs.HOME_TILT

    def go_home(self):
        self.pan = acs.HOME_PAN
        self.tilt = acs.HOME_TILT

    def track(self, center, image_shape):
        image_height, image_width = image_shape[:2]
        center_x, center_y = center
        pan_step = axis_correction(center_x, image_width, acs.CAMERA_HFOV_DEG, acs.PAN_DIRECTION)
        tilt_step = axis_correction(center_y, image_height, acs.CAMERA_VFOV_DEG, acs.TILT_DIRECTION)
        self.pan = clamp(self.pan + pan_step, acs.PAN_MIN, acs.PAN_MAX)
        self.tilt = clamp(self.tilt + tilt_step, acs.TILT_MIN, acs.TILT_MAX)