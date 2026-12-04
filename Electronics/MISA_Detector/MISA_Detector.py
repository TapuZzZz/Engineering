import cv2
from core import net_mdns
from core import cam_receiver
from core import det_settings
from core import det_dataset


def choose_run_mode():
    print("Choose mode:")
    print("  1 ->> Collect images")
    print("  2 ->> Detect")

    while True:
        choice = input("> ")
        if choice == "1":
            return det_settings.RunMode.COLLECT
        if choice == "2":
            return det_settings.RunMode.DETECT
        print("Invalid choice, try again")

def run_detect_mode(cam):
    print("[DETECT] Not implemented yet")

def run_collect_mode(cam):
    print("[COLLECT] Press 's' to save, 'q' to quit")
    last_image = None

    while True:
        image = cam.get_latest_image()
        if image is not None:
            last_image = image
            cv2.imshow("Camera", image)

        key = cv2.waitKey(1) & 0xFF
        if key == ord("s") and last_image is not None:
            det_dataset.save_image(last_image)
        if key == ord("q"):
            break

def main():
    run_mode = choose_run_mode()
    zc, info = net_mdns.start_mdns()

    try:
        cam = cam_receiver.CamReceiver()  
        cam.start()

        if run_mode == det_settings.RunMode.COLLECT:
            run_collect_mode(cam)
        elif run_mode == det_settings.RunMode.DETECT:
            run_detect_mode(cam)
            
    finally:    
        cv2.destroyAllWindows()
        net_mdns.stop_mdns(zc, info)

if __name__ == "__main__":
    main()