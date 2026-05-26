// 25BCE2270 YASHRAJ KANAWADE

#include <iostream>
#include <string>
using namespace std;
//Base class
class NetworkComponent {
protected:
    string componentID;
    string location;
    bool hasFault;
    static int totalComponents; //static function so it can be shared to all the objects at the same time 

public:
    //Constructor
    NetworkComponent(string id, string loc) {
        componentID = id;
        location = loc;
        hasFault = false;
        totalComponents++; 
    }

    // Virtual functions
    virtual void detectFault() {
        cout << "[Base] Detecting fault on " << componentID << endl;
    }

    virtual void repair() {
        cout << "[Base] Repairing " << componentID << endl;
    }

    virtual void displayInfo() {
        cout << "[Component] ID: " << componentID
             << " | Location: " << location
             << " | Fault: " << (hasFault ? "YES" : "NO") << endl;
    }

    // Static method
    static int getTotalComponents() {
        return totalComponents;
    }

    // Virtual destructor
    virtual ~NetworkComponent() {
        cout << "Component " << componentID << " removed from system." << endl;
    }
};

// Static member definition 
int NetworkComponent::totalComponents = 0;

// DERIVED CLASS 1: FiberCable
class FiberCable : public NetworkComponent {
private:
    float lengthKm;
    string faultType; // The faults here we are addressing are "Break", "Bend", or "None"

public:
    FiberCable(string id, string loc, float length, string fault = "None")
        : NetworkComponent(id, loc) {
        lengthKm = length;
        faultType = fault;
        if (faultType != "None") hasFault = true;
    }

    void detectFault() override {
        cout << "\n[FiberCable] Running OTDR scan on cable " << componentID
             << " (" << lengthKm << " km) at " << location << endl;
        if (faultType != "None") {
            hasFault = true;
            cout << ">> Fault detected: " << faultType << endl;
        } else {
            cout << ">> Cable is clean. No fault." << endl;
        }
    }
    void repair() override {
        if (hasFault) {
            cout << "\n[FiberCable] Splicing broken fiber on cable " << componentID << endl;
            hasFault = false;
            faultType = "None";
            cout << ">> Cable repaired successfully." << endl;
        }
    }

    void displayInfo() override {
        cout << "[Cable] ID: " << componentID
             << " | Location: " << location
             << " | Length: " << lengthKm << " km"
             << " | Fault: " << (hasFault ? faultType : "None") << endl;
    }
};
// DERIVED CLASS 2: Repeater
class Repeater : public NetworkComponent {
private:
    int signalStrength; // current signal in dBm
    int minThreshold;   // minimum acceptable signal

public:
    Repeater(string id, string loc, int signal, int minThresh)
        : NetworkComponent(id, loc) {
        signalStrength = signal;
        minThreshold = minThresh;
        if (signalStrength < minThreshold) hasFault = true;
    }

    void detectFault() override {
        cout << "\n[Repeater] Checking signal on repeater " << componentID
             << " at " << location << endl;
        if (signalStrength < minThreshold) {
            hasFault = true;
            cout << ">> Weak signal detected: " << signalStrength
                 << " dBm (min: " << minThreshold << " dBm)" << endl;
        } else {
            cout << ">> Signal OK: " << signalStrength << " dBm" << endl;
        }
    }
    void repair() override {
        if (hasFault) {
            cout << "\n[Repeater] Boosting amplifier on repeater " << componentID << endl;
            signalStrength = 30; // restored value
            hasFault = false;
            cout << ">> Signal restored to " << signalStrength << " dBm" << endl;
        }
    }

    void displayInfo() override {
        cout << "[Repeater] ID: " << componentID
             << " | Location: " << location
             << " | Signal: " << signalStrength << " dBm"
             << " | Fault: " << (hasFault ? "YES" : "NO") << endl;
    }
};
// DERIVED CLASS 3: OpticalSwitch
class OpticalSwitch : public NetworkComponent {
private:
    int portCount;
    int failedPorts;

public:
    OpticalSwitch(string id, string loc, int ports, int failed = 0)
        : NetworkComponent(id, loc) {
        portCount = ports;
        failedPorts = failed;
        if (failedPorts > 0) hasFault = true;
    }

    void detectFault() override {
        cout << "\n[OpticalSwitch] Running port diagnostics on switch " << componentID
             << " at " << location << endl;
        if (failedPorts > 0) {
            hasFault = true;
            cout << ">> " << failedPorts << " out of " << portCount
                 << " ports are unresponsive." << endl;
        } else {
            cout << ">> All " << portCount << " ports are operational." << endl;
        }
    }

    void repair() override {
        if (hasFault) {
            cout << "\n[OpticalSwitch] Resetting failed ports on switch " << componentID << endl;
            failedPorts = 0;
            hasFault = false;
            cout << ">> All ports restored." << endl;
        }
    }

    void displayInfo() override {
        cout << "[Switch] ID: " << componentID
             << " | Location: " << location
             << " | Ports: " << portCount
             << " | Failed Ports: " << failedPorts
             << " | Fault: " << (hasFault ? "YES" : "NO") << endl;
    }
};
// MAIN FUNCTION
int main() {
    cout << "---------------------------------------------" << endl;
    cout << " Fiber Optic Network Fault Tracker" << endl;
    cout << "---------------------------------------------" << endl;

    // Dynamic memory allocation using base class pointers
    NetworkComponent* components[4];

    // Sample Input: Creating different component types dynamically
    components[0] = new FiberCable("CAB-01", "Mumbai-Pune Route", 120.5, "Break");
    components[1] = new Repeater("REP-01", "Pune Junction", 15, 20);
    components[2] = new OpticalSwitch("SWT-01", "Chennai Hub", 24, 3);
    components[3] = new FiberCable("CAB-02", "Delhi-Agra Route", 200.0); // No fault

    cout << "\nTotal Components Registered: "
         << NetworkComponent::getTotalComponents() << endl;

    // Display initial status
    cout << "\n--- Current Network Status ---" << endl;
    for (int i = 0; i < 4; i++) components[i]->displayInfo();

    // Polymorphism: same function call, different behavior per type
    cout << "\n--- Running Fault Detection on All Components ---" << endl;
    for (int i = 0; i < 4; i++) components[i]->detectFault();

    // Repair all faulty components
    cout << "\n--- Repairing Faulty Components ---" << endl;
    for (int i = 0; i < 4; i++) components[i]->repair();

    // Display updated status
    cout << "\n--- Updated Network Status After Repairs ---" << endl;
    for (int i = 0; i < 4; i++) components[i]->displayInfo();

    // Free dynamically allocated memory (virtual destructor is called)
    cout << "\n--- Shutting Down System ---" << endl;
    for (int i = 0; i < 4; i++) delete components[i];

    cout << "\nSystem shutdown complete." << endl;

    return 0;
}