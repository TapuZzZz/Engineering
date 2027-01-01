import { useEffect, useState } from "react";
import "./App.css";

type HardwareStatus = {
  pan: number;
  tilt: number;
};

export default function App() {
  const [hardware, setHardware] = useState<HardwareStatus | null>(null);

  if (hardware === null) {
    return <h1>Hardware is not connected</h1>;
  }

  return (
    <>
      <p>Pan: {hardware.pan}</p>
      <p>Pan: {hardware.pan}</p>
    </>
  );

  async function loadStatus() {
    const response = await fetch("/status");
    const status = await response.json();
    setHardware(status.hardware);
  }

  useEffect(() => {
    const timer = setInterval(loadStatus, 200);
    return () => clearInterval(timer);
  }, []);
}
