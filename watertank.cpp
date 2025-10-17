#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

// ===== Base Component =====
class SystemComponent {
protected:
    string name;
public:
    SystemComponent(string n) : name(n) {}
    virtual ~SystemComponent() {
        cout << "Destroying " << name << "..." << endl;
    }
    virtual void displayStatus() = 0; // pure virtual
};

// ===== Water Sensor =====
class WaterSensor : public SystemComponent {
private:
    double level;   // current water percentage
public:
    WaterSensor(double init=50.0) : SystemComponent("Water Sensor"), level(init) {}
    ~WaterSensor() {
        cout << "Water Sensor shutdown complete" << endl;
    }
    double getLevel() const { return level; }
    void useWater(double amount) {
        level -= amount;
        if (level < 0) level = 0;
    }
    void addWater(double amount) {
        level += amount;
        if (level > 100) level = 100;
    }
    void displayStatus() override {
        cout << "[Water Sensor] Level: " << level << "%" << endl;
    }
    bool isLow() const { return level < 30; }
    bool isHigh() const { return level > 90; }
    bool isCriticalLow() const { return level < 10; }
    bool isCriticalHigh() const { return level > 95; }
};

// ===== Pump Control =====
class PumpControl : public SystemComponent {
private:
    bool isOn;
    bool manualOverride;
public:
    PumpControl() : SystemComponent("Pump Control"), isOn(false), manualOverride(false) {}
    ~PumpControl() {
        cout << "Pump Control shutdown complete" << endl;
    }
    void turnOn() { if (!manualOverride) isOn = true; }
    void turnOff() { if (!manualOverride) isOn = false; }
    void setManualOverride(bool mode) {
        manualOverride = mode;
        if (mode) {
            isOn = false;
            cout << "Manual override activated." << endl;
        } else {
            cout << "Manual override deactivated." << endl;
        }
    }
    bool status() const { return isOn; }
    void displayStatus() override {
        cout << "[Pump Control] Pump is " << (isOn ? "ON" : "OFF");
        if (manualOverride) cout << " (Manual Override Active)";
        cout << endl;
    }
};

// ===== Controller =====
class Controller : public SystemComponent {
private:
    WaterSensor sensor;
    PumpControl pump;
public:
    Controller() : SystemComponent("Controller"), sensor(60.0) {}
    ~Controller() {
        cout << "Controller shutdown complete" << endl;
    }
    void runCycle() {
        // random usage 0–2%, inflow if pump is on
        double usage = (rand() % 200) / 100.0;
        double inflow = pump.status() ? 5.0 : 0.0;
        sensor.useWater(usage);
        sensor.addWater(inflow);

        // Pump logic
        if (sensor.isLow()) pump.turnOn();
        if (sensor.isHigh()) pump.turnOff();

        // Display
        sensor.displayStatus();
        pump.displayStatus();

        // Alerts
        if (sensor.isCriticalLow()) cout << "!!! ALERT: Water critically low !!!" << endl;
        if (sensor.isCriticalHigh()) cout << "!!! ALERT: Overflow risk !!!" << endl;
    }
    void manualOn() {
        pump.turnOn();
        cout << "Pump turned ON manually." << endl;
    }
    void manualOff() {
        pump.turnOff();
        cout << "Pump turned OFF manually." << endl;
    }
    void overrideOn() { pump.setManualOverride(true); }
    void overrideOff() { pump.setManualOverride(false); }
    void displayStatus() override {
        sensor.displayStatus();
        pump.displayStatus();
    }
};

// ===== Main Menu =====
int main() {
    srand(time(0));
    Controller ctrl;
    int choice;
    do {
        cout << "\n=== Water Tank Control Menu ===" << endl;
        cout << "1. View Status" << endl;
        cout << "2. Run 1 Cycle" << endl;
        cout << "3. Run 10 Cycles" << endl;
        cout << "4. Manual Pump ON" << endl;
        cout << "5. Manual Pump OFF" << endl;
        cout << "6. Enable Override" << endl;
        cout << "7. Disable Override" << endl;
        cout << "0. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;

        switch(choice) {
            case 1: ctrl.displayStatus(); break;
            case 2: ctrl.runCycle(); break;
            case 3: for (int i=0;i<10;i++) ctrl.runCycle(); break;
            case 4: ctrl.manualOn(); break;
            case 5: ctrl.manualOff(); break;
            case 6: ctrl.overrideOn(); break;
            case 7: ctrl.overrideOff(); break;
            case 0: cout << "Exiting..." << endl; break;
            default: cout << "Invalid choice!" << endl;
        }
    } while(choice != 0);
    return 0;
}



