import { useEffect, useState } from "react";
import "./App.css";

type HardwareStatus = {
  pan: number;
  tilt: number;
  distance: number;
  laser: boolean;
  audio: boolean;
};

export default function App() {
  const [hardware, setHardware] = useState<HardwareStatus | null>(null);
  const [savedImage, setSavedImage] = useState("");

  useEffect(() => {
    const timer = setInterval(loadStatus, 200);
    return () => clearInterval(timer);
  }, []);

  return (
    <div className="dashboard">
      <img className="video" src="/live" />
      <div className="data">
        <h1>MISA</h1>
        {hardware === null && (
          <p className="offline">Hardware is not connected</p>
        )}
        {hardware !== null && (
          <div>
            <p>
              Pan <b>{hardware.pan}°</b>
            </p>
            <p>
              Tilt <b>{hardware.tilt}°</b>
            </p>
            <p>
              Distance <b>{hardware.distance} cm</b>
            </p>
            <p>
              Laser <b>{hardware.laser ? "ON" : "OFF"}</b>
            </p>
            <p>
              Audio <b>{hardware.audio ? "ON" : "OFF"}</b>
            </p>
          </div>
        )}
        <button onClick={saveImage}>Save image</button>
        <p>{savedImage}</p>
      </div>
    </div>
  );

  async function saveImage() {
    const response = await fetch("/save", { method: "POST" });
    const result = await response.json();
    setSavedImage(result.saved ?? "No image yet");
  }

  async function loadStatus() {
    const response = await fetch("/status");
    const status = await response.json();
    setHardware(status.hardware);
  }
}
