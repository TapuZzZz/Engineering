import struct


class FrameBuilder:
    _HEADER_FORMAT = ">HHH"
    _HEADER_SIZE = 6

    def __init__(self):
        self._frame_id = None
        self._chunk_count = 0
        self._chunks = {}

    def add_packet(self, packet):
        if len(packet) <= self._HEADER_SIZE:
            return None

        header = packet[:self._HEADER_SIZE]
        data = packet[self._HEADER_SIZE:]
        frame_id, chunk_index, chunk_count = struct.unpack(self._HEADER_FORMAT, header)

        if frame_id != self._frame_id:
            self._start_new_frame(frame_id, chunk_count)

        self._chunks[chunk_index] = data

        if len(self._chunks) < self._chunk_count:
            return None

        return self._join_chunks()

    def _start_new_frame(self, frame_id, chunk_count):
        self._frame_id = frame_id
        self._chunk_count = chunk_count
        self._chunks = {}

    def _join_chunks(self):
        frame = b""

        for chunk_index in sorted(self._chunks):
            frame += self._chunks[chunk_index]

        return frame