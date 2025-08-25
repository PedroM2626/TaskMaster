#ifndef AUTOMATION_H
#define AUTOMATION_H

#include <thread>
#include <atomic>
#include <chrono>
#include <vector>
#include <string>
#include <random>

#ifdef _WIN32
#include <windows.h>
#elif __APPLE__
#include <ApplicationServices/ApplicationServices.h>
#endif

// For Replit environment - use simulation mode
#define REPLIT_SIMULATION_MODE

struct Point {
    int x, y;
    Point(int x = 0, int y = 0) : x(x), y(y) {}
};

struct ClickConfig {
    int interval;
    Point position;
    std::string button;
    int count;
};

struct KeySmasherConfig {
    std::string sequence;
    int interval;
    int repeat;
    bool randomize;
};

struct AntiAFKConfig {
    int interval;
    std::string action;
    int range;
    bool subtle;
};

struct TaskAction {
    std::string type;
    Point position;
    std::string button;
    std::string key;
    std::string text;
    int delay;
    int duration;
};

struct TaskerConfig {
    std::vector<TaskAction> sequence;
    int repeat;
    int delay;
};

class AutomationEngine {
private:
    std::atomic<bool> clickerRunning{false};
    std::atomic<bool> keySmasherRunning{false};
    std::atomic<bool> antiAFKRunning{false};
    std::atomic<bool> taskerRunning{false};
    
    std::thread clickerThread;
    std::thread keySmasherThread;
    std::thread antiAFKThread;
    std::thread taskerThread;
    
    std::mt19937 rng{std::chrono::steady_clock::now().time_since_epoch().count()};
    
    // Platform-specific display/connection handles
#ifdef REPLIT_SIMULATION_MODE
    // Simulation mode - no platform specific handles needed
#endif

public:
    AutomationEngine();
    ~AutomationEngine();
    
    // Auto Clicker
    bool startAutoClicker(const ClickConfig& config);
    void stopAutoClicker();
    bool isClickerRunning() const { return clickerRunning; }
    
    // Key Smasher
    bool startKeySmasher(const KeySmasherConfig& config);
    void stopKeySmasher();
    bool isKeySmasherRunning() const { return keySmasherRunning; }
    
    // Anti-AFK
    bool startAntiAFK(const AntiAFKConfig& config);
    void stopAntiAFK();
    bool isAntiAFKRunning() const { return antiAFKRunning; }
    
    // Auto Tasker
    bool startAutoTasker(const TaskerConfig& config);
    void stopAutoTasker();
    bool isTaskerRunning() const { return taskerRunning; }
    
    // Utility functions
    Point getCurrentMousePosition();
    void emergencyStopAll();
    
private:
    // Input simulation functions
    void simulateMouseClick(const Point& pos, const std::string& button);
    void simulateKeyPress(const std::string& key);
    void simulateKeyType(const std::string& text);
    void simulateMouseMove(const Point& pos);
    void simulateMouseScroll(int delta);
    
    // Thread functions
    void clickerWorker(ClickConfig config);
    void keySmasherWorker(KeySmasherConfig config);
    void antiAFKWorker(AntiAFKConfig config);
    void taskerWorker(TaskerConfig config);
    
    // Helper functions
    void sleepMs(int milliseconds);
    std::vector<std::string> splitString(const std::string& str);
    int getRandomNumber(int min, int max);
    
    // Platform-specific key mapping
    int getKeyCode(const std::string& key);
    int getMouseButton(const std::string& button);
};

#endif // AUTOMATION_H
