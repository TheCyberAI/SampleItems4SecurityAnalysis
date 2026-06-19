#include <cstdint>

// Mock function representing a hardware timer (e.g., microsecond tick)
extern uint32_t getSystemTimeMicroseconds();

class FlightScheduler {
private:
    uint32_t last_1000Hz_time = 0;
    uint32_t last_100Hz_time = 0;
    uint32_t last_10Hz_time = 0;

public:
    void run() {
        while (true) {
            uint32_t current_time = getSystemTimeMicroseconds();

            // 1000 Hz Loop (Every 1,000 microseconds) - Fast Physics
            if (current_time - last_1000Hz_time >= 1000) {
                last_1000Hz_time = current_time;
                readGyroscope();
                updateAttitudePID();
                writeMotors();
            }

            // 100 Hz Loop (Every 10,000 microseconds) - Navigation
            if (current_time - last_100Hz_time >= 10000) {
                last_100Hz_time = current_time;
                readGPS();
                updateNavigation();
            }

            // 10 Hz Loop (Every 100,000 microseconds) - Telemetry
            if (current_time - last_10Hz_time >= 100000) {
                last_10Hz_time = current_time;
                transmitTelemetry();
                blinkStatusLED();
            }
        }
    }

private:
    void readGyroscope() { /* Read I2C/SPI sensors */ }
    void updateAttitudePID() { /* Run the PID code from Example 1 */ }
    void writeMotors() { /* Update PWM signals */ }
    void readGPS() { /* Parse NMEA serial data */ }
    void updateNavigation() { /* Update waypoints */ }
    void transmitTelemetry() { /* Send radio data */ }
    void blinkStatusLED() { /* Heartbeat indicator */ }
};