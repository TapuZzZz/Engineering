import cv2
from core import cam_receiver
from core import net_mdns

def main():
    zc, info = net_mdns.start_mdns()

    try:
        cam = cam_receiver.CamReceiver()
        cam.start()

        while True:
            image = cam.get_latest_image()
            if image is not None:
                cv2.imshow("MISA CAM", image)

            if cv2.waitKey(1) & 0xFF == ord("q"):
                break
    finally:
        cv2.destroyAllWindows()
        net_mdns.stop_mdns(zc, info)

if __name__ == "__main__":
    main()