#include "automation.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>

AutomationEngine::AutomationEngine() {
#ifdef REPLIT_SIMULATION_MODE
    std::cout << "Desktop Automation Engine initialized in simulation mode" << std::endl;
#endif
}

AutomationEngine::~AutomationEngine() {
    emergencyStopAll();
}

bool AutomationEngine::startAutoClicker(const ClickConfig& config) {
    if (clickerRunning) {
        return false;
    }
    
    clickerRunning = true;
    clickerThread = std::thread(&AutomationEngine::clickerWorker, this, config);
    return true;
}

void AutomationEngine::stopAutoClicker() {
    clickerRunning = false;
    if (clickerThread.joinable()) {
        clickerThread.join();
    }
}

bool AutomationEngine::startKeySmasher(const KeySmasherConfig& config) {
    if (keySmasherRunning) {
        return false;
    }
    
    keySmasherRunning = true;
    keySmasherThread = std::thread(&AutomationEngine::keySmasherWorker, this, config);
    return true;
}

void AutomationEngine::stopKeySmasher() {
    keySmasherRunning = false;
    if (keySmasherThread.joinable()) {
        keySmasherThread.join();
    }
}

bool AutomationEngine::startAntiAFK(const AntiAFKConfig& config) {
    if (antiAFKRunning) {
        return false;
    }
    
    antiAFKRunning = true;
    antiAFKThread = std::thread(&AutomationEngine::antiAFKWorker, this, config);
    return true;
}

void AutomationEngine::stopAntiAFK() {
    antiAFKRunning = false;
    if (antiAFKThread.joinable()) {
        antiAFKThread.join();
    }
}

bool AutomationEngine::startAutoTasker(const TaskerConfig& config) {
    if (taskerRunning) {
        return false;
    }
    
    taskerRunning = true;
    taskerThread = std::thread(&AutomationEngine::taskerWorker, this, config);
    return true;
}

void AutomationEngine::stopAutoTasker() {
    taskerRunning = false;
    if (taskerThread.joinable()) {
        taskerThread.join();
    }
}

Point AutomationEngine::getCurrentMousePosition() {
#ifdef REPLIT_SIMULATION_MODE
    // Return simulated mouse position
    return Point(getRandomNumber(100, 800), getRandomNumber(100, 600));
#elif _WIN32
    POINT point;
    GetCursorPos(&point);
    return Point(point.x, point.y);
#elif __APPLE__
    CGEventRef event = CGEventCreate(NULL);
    CGPoint cursor = CGEventGetLocation(event);
    CFRelease(event);
    return Point((int)cursor.x, (int)cursor.y);
#else
    return Point(0, 0);
#endif
}

void AutomationEngine::emergencyStopAll() {
    stopAutoClicker();
    stopKeySmasher();
    stopAntiAFK();
    stopAutoTasker();
}

void AutomationEngine::simulateMouseClick(const Point& pos, const std::string& button) {
#ifdef REPLIT_SIMULATION_MODE
    std::cout << "Simulating " << button << " mouse click at (" << pos.x << ", " << pos.y << ")" << std::endl;
    sleepMs(10); // Simulate click delay
#elif _WIN32
    SetCursorPos(pos.x, pos.y);
    
    DWORD downFlag, upFlag;
    if (button == "left") {
        downFlag = MOUSEEVENTF_LEFTDOWN;
        upFlag = MOUSEEVENTF_LEFTUP;
    } else if (button == "right") {
        downFlag = MOUSEEVENTF_RIGHTDOWN;
        upFlag = MOUSEEVENTF_RIGHTUP;
    } else if (button == "middle") {
        downFlag = MOUSEEVENTF_MIDDLEDOWN;
        upFlag = MOUSEEVENTF_MIDDLEUP;
    } else {
        return;
    }
    
    mouse_event(downFlag, 0, 0, 0, 0);
    Sleep(10);
    mouse_event(upFlag, 0, 0, 0, 0);
    
#elif __APPLE__
    CGEventRef moveEvent = CGEventCreateMouseEvent(NULL, kCGEventMouseMoved, 
                                                   CGPointMake(pos.x, pos.y), kCGMouseButtonLeft);
    CGEventPost(kCGHIDEventTap, moveEvent);
    CFRelease(moveEvent);
    
    CGEventType downType, upType;
    CGMouseButton mouseButton;
    
    if (button == "left") {
        downType = kCGEventLeftMouseDown;
        upType = kCGEventLeftMouseUp;
        mouseButton = kCGMouseButtonLeft;
    } else if (button == "right") {
        downType = kCGEventRightMouseDown;
        upType = kCGEventRightMouseUp;
        mouseButton = kCGMouseButtonRight;
    } else if (button == "middle") {
        downType = kCGEventOtherMouseDown;
        upType = kCGEventOtherMouseUp;
        mouseButton = kCGMouseButtonCenter;
    } else {
        return;
    }
    
    CGEventRef clickDown = CGEventCreateMouseEvent(NULL, downType, 
                                                   CGPointMake(pos.x, pos.y), mouseButton);
    CGEventRef clickUp = CGEventCreateMouseEvent(NULL, upType, 
                                                 CGPointMake(pos.x, pos.y), mouseButton);
    
    CGEventPost(kCGHIDEventTap, clickDown);
    usleep(10000);
    CGEventPost(kCGHIDEventTap, clickUp);
    
    CFRelease(clickDown);
    CFRelease(clickUp);
#endif
}

void AutomationEngine::simulateKeyPress(const std::string& key) {
#ifdef REPLIT_SIMULATION_MODE
    std::cout << "Simulating key press: " << key << std::endl;
    sleepMs(10); // Simulate key press delay
#elif _WIN32
    // Handle special key combinations
    if (key.find('+') != std::string::npos) {
        std::vector<std::string> keys = splitString(key);
        std::vector<WORD> vkeys;
        
        for (const auto& k : keys) {
            WORD vk = getKeyCode(k);
            if (vk != 0) {
                vkeys.push_back(vk);
                keybd_event(vk, 0, 0, 0);
            }
        }
        
        Sleep(10);
        
        for (auto it = vkeys.rbegin(); it != vkeys.rend(); ++it) {
            keybd_event(*it, 0, KEYEVENTF_KEYUP, 0);
        }
    } else {
        WORD vk = getKeyCode(key);
        if (vk != 0) {
            keybd_event(vk, 0, 0, 0);
            Sleep(10);
            keybd_event(vk, 0, KEYEVENTF_KEYUP, 0);
        }
    }
    
#elif __APPLE__
    // macOS implementation would go here
    // This is more complex and would require additional frameworks
#endif
}

void AutomationEngine::simulateKeyType(const std::string& text) {
    for (char c : text) {
        std::string key(1, c);
        simulateKeyPress(key);
        sleepMs(50);
    }
}

void AutomationEngine::simulateMouseMove(const Point& pos) {
#ifdef REPLIT_SIMULATION_MODE
    std::cout << "Simulating mouse move to (" << pos.x << ", " << pos.y << ")" << std::endl;
#elif _WIN32
    SetCursorPos(pos.x, pos.y);
#elif __APPLE__
    CGEventRef moveEvent = CGEventCreateMouseEvent(NULL, kCGEventMouseMoved, 
                                                   CGPointMake(pos.x, pos.y), kCGMouseButtonLeft);
    CGEventPost(kCGHIDEventTap, moveEvent);
    CFRelease(moveEvent);
#endif
}

void AutomationEngine::simulateMouseScroll(int delta) {
#ifdef REPLIT_SIMULATION_MODE
    std::cout << "Simulating mouse scroll: " << delta << std::endl;
#elif _WIN32
    mouse_event(MOUSEEVENTF_WHEEL, 0, 0, delta, 0);
#elif __APPLE__
    CGEventRef scrollEvent = CGEventCreateScrollWheelEvent(NULL, kCGScrollEventUnitLine, 1, delta);
    CGEventPost(kCGHIDEventTap, scrollEvent);
    CFRelease(scrollEvent);
#endif
}

void AutomationEngine::clickerWorker(ClickConfig config) {
    int clickCount = 0;
    
    while (clickerRunning && (config.count == 0 || clickCount < config.count)) {
        simulateMouseClick(config.position, config.button);
        clickCount++;
        
        sleepMs(config.interval);
    }
    
    clickerRunning = false;
}

void AutomationEngine::keySmasherWorker(KeySmasherConfig config) {
    std::vector<char> keys(config.sequence.begin(), config.sequence.end());
    int repeatCount = 0;
    
    while (keySmasherRunning && (config.repeat == 0 || repeatCount < config.repeat)) {
        if (config.randomize) {
            std::shuffle(keys.begin(), keys.end(), rng);
        }
        
        for (char key : keys) {
            if (!keySmasherRunning) break;
            
            std::string keyStr(1, key);
            simulateKeyPress(keyStr);
            sleepMs(config.interval);
        }
        
        repeatCount++;
    }
    
    keySmasherRunning = false;
}

void AutomationEngine::antiAFKWorker(AntiAFKConfig config) {
    Point originalPos = getCurrentMousePosition();
    
    while (antiAFKRunning) {
        if (config.action == "mouse_move") {
            Point currentPos = getCurrentMousePosition();
            int offsetX = getRandomNumber(-config.range, config.range);
            int offsetY = getRandomNumber(-config.range, config.range);
            
            if (config.subtle) {
                offsetX = std::max(-2, std::min(2, offsetX));
                offsetY = std::max(-2, std::min(2, offsetY));
            }
            
            simulateMouseMove(Point(currentPos.x + offsetX, currentPos.y + offsetY));
            sleepMs(100);
            simulateMouseMove(currentPos);
            
        } else if (config.action == "key_press") {
            simulateKeyPress("shift");
            
        } else if (config.action == "mouse_click") {
            Point currentPos = getCurrentMousePosition();
            simulateMouseClick(currentPos, "left");
            
        } else if (config.action == "scroll") {
            simulateMouseScroll(1);
            sleepMs(100);
            simulateMouseScroll(-1);
        }
        
        sleepMs(config.interval * 1000);
    }
    
    antiAFKRunning = false;
}

void AutomationEngine::taskerWorker(TaskerConfig config) {
    int repeatCount = 0;
    
    while (taskerRunning && (config.repeat == 0 || repeatCount < config.repeat)) {
        for (const auto& action : config.sequence) {
            if (!taskerRunning) break;
            
            if (action.type == "click") {
                simulateMouseClick(action.position, action.button);
            } else if (action.type == "key") {
                simulateKeyPress(action.key);
            } else if (action.type == "type") {
                simulateKeyType(action.text);
            } else if (action.type == "wait") {
                sleepMs(action.duration);
            } else if (action.type == "move") {
                simulateMouseMove(action.position);
            } else if (action.type == "scroll") {
                simulateMouseScroll(action.duration);
            }
            
            sleepMs(action.delay);
        }
        
        repeatCount++;
        if (config.repeat > 0 && repeatCount < config.repeat) {
            sleepMs(config.delay);
        }
    }
    
    taskerRunning = false;
}

void AutomationEngine::sleepMs(int milliseconds) {
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

std::vector<std::string> AutomationEngine::splitString(const std::string& str) {
    std::vector<std::string> result;
    std::stringstream ss(str);
    std::string item;
    
    while (std::getline(ss, item, '+')) {
        result.push_back(item);
    }
    
    return result;
}

int AutomationEngine::getRandomNumber(int min, int max) {
    std::uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}

int AutomationEngine::getKeyCode(const std::string& key) {
#ifdef REPLIT_SIMULATION_MODE
    // Return dummy key codes for simulation
    if (key == "space" || key == "enter" || key == "tab" || 
        key == "shift" || key == "ctrl" || key == "alt" || 
        key == "escape" || key == "backspace" || key == "delete" ||
        key == "up" || key == "down" || key == "left" || key == "right") {
        return 1; // Valid simulation key
    }
    
    if (key.length() == 1) {
        char c = key[0];
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) {
            return 1; // Valid simulation key
        }
    }
    
    return 0;
#elif _WIN32
    if (key == "space") return VK_SPACE;
    if (key == "enter") return VK_RETURN;
    if (key == "tab") return VK_TAB;
    if (key == "shift") return VK_SHIFT;
    if (key == "ctrl") return VK_CONTROL;
    if (key == "alt") return VK_MENU;
    if (key == "escape") return VK_ESCAPE;
    if (key == "backspace") return VK_BACK;
    if (key == "delete") return VK_DELETE;
    if (key == "up") return VK_UP;
    if (key == "down") return VK_DOWN;
    if (key == "left") return VK_LEFT;
    if (key == "right") return VK_RIGHT;
    
    if (key.length() == 1) {
        char c = std::toupper(key[0]);
        if (c >= 'A' && c <= 'Z') return c;
        if (c >= '0' && c <= '9') return c;
    }
    
    return 0;
    
#else
    return 0;
#endif
}

int AutomationEngine::getMouseButton(const std::string& button) {
#ifdef REPLIT_SIMULATION_MODE
    if (button == "left") return 1;
    if (button == "middle") return 2;
    if (button == "right") return 3;
    return 0;
#elif _WIN32
    return 0; // Windows uses different approach
#else
    return 0;
#endif
}
