#include <cstdint>
#include <array>

// A simple structure to hold one frame of flight data
struct FlightFrame {
    uint32_t timestamp;
    float roll, pitch, yaw;
    float battery_voltage;
};

template <size_t Size>
class TelemetryRingBuffer {
private:
    std::array<FlightFrame, Size> buffer;
    size_t head = 0;
    size_t tail = 0;
    bool is_full = false;

public:
    // Insert new data, overwriting oldest if full
    void push(const FlightFrame& frame) {
        buffer[head] = frame;
        
        if (is_full) {
            // If full, tail moves forward with head to drop oldest data
            tail = (tail + 1) % Size;
        }
        
        head = (head + 1) % Size;
        is_full = head == tail;
    }

    // Read oldest data
    bool pop(FlightFrame& out_frame) {
        if (isEmpty()) return false;

        out_frame = buffer[tail];
        is_full = false;
        tail = (tail + 1) % Size;
        return true;
    }

    bool isEmpty() const {
        return (!is_full && (head == tail));
    }
};

// Instantiate a buffer for 500 frames of data at compile time
TelemetryRingBuffer<500> blackBoxLog;