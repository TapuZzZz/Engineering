import cv2
from core import net_mdns
from core import cam_receiver
from core import det_settings
from core import det_dataset

def main():
    zc, info = net_mdns.start_mdns()

    try:
        cam = cam_receiver.CamReceiver()  
        cam.start()
            
    finally:    
        cv2.destroyAllWindows()
        net_mdns.stop_mdns(zc, info)

if __name__ == "__main__":
    main()