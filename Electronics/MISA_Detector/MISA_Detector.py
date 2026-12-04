import cv2
from core import cam_receiver
from core import net_mdns

def main():
    zc, info = net_mdns.start_mdns()
    
    try:
        cam = cam_receiver.CamReceiver()
        cam.start()
        was_connected = False

        while True:
            is_connected = cam.is_connected()
            if is_connected != was_connected:
                print("[CAM] Connected" if is_connected else "[CAM] Disconnected")
                was_connected = is_connected

            image = cam.get_latest_image()
            if image is not None:
                cv2.putText(image, f"FPS: {cam.get_fps():.1f}", (10, 30), cv2.FONT_HERSHEY_SIMPLEX, 1, (0, 255, 0), 2)
                cv2.imshow("MISA CAM", image)

            if cv2.waitKey(1) & 0xFF == ord("q"):
                break
    finally:
        cv2.destroyAllWindows()
        net_mdns.stop_mdns(zc, info)

if __name__ == "__main__":
    main()