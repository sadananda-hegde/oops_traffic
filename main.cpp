#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <chrono>

// Enum class for traffic light states
enum class LightState {
    GREEN,
    YELLOW,
    RED
};

// Enum class for directions
enum class Direction {
    NORTH,
    SOUTH,
    EAST,
    WEST
};

// Forward declarations
class Vehicle;
class Intersection;

// TrafficLight class definition
class TrafficLight {
private:
    LightState state;

public:
    // Constructor to initialize the light state
    TrafficLight(LightState initialState = LightState::RED) : state(initialState) {}
    
    // Method to set the traffic light state
    void setState(LightState newState) {
        state = newState;
    }
    
    // Method to get the current traffic light state
    LightState getState() const {
        return state;
    }
};

// Abstract base class Vehicle
class Vehicle {
protected:
    std::string name;

public:
    // Virtual destructor
    virtual ~Vehicle() = default;
    
    // Pure virtual function for priority
    virtual int getPriority() const = 0;
    
    // Public method to get the vehicle name
    std::string getName() const {
        return name;
    }
};

// Car class derived from Vehicle
class Car : public Vehicle {
public:
    // Constructor to initialize the name
    Car(const std::string& vehicleName) {
        name = vehicleName;
    }
    
    // Override getPriority() - Car has priority 1
    int getPriority() const override {
        return 1;
    }
};

// Ambulance class derived from Vehicle
class Ambulance : public Vehicle {
public:
    // Constructor to initialize the name
    Ambulance(const std::string& vehicleName) {
        name = vehicleName;
    }
    
    // Override getPriority() - Ambulance has priority 10
    int getPriority() const override {
        return 10;
    }
};

// Intersection class
class Intersection {
private:
    std::map<Direction, TrafficLight> lights;

public:
    // Constructor that initializes all lights to RED
    Intersection() {
        lights[Direction::NORTH] = TrafficLight(LightState::RED);
        lights[Direction::SOUTH] = TrafficLight(LightState::RED);
        lights[Direction::EAST] = TrafficLight(LightState::RED);
        lights[Direction::WEST] = TrafficLight(LightState::RED);
    }
    
    // Method to set the state of a specific traffic light
    void setLightState(Direction dir, LightState state) {
        lights[dir].setState(state);
    }
    
    // Method to check an arriving vehicle
    void checkVehicle(const Vehicle& vehicle, Direction atDirection) {
        if (vehicle.getPriority() > 5) {
            std::cout << "Prioritizing emergency vehicle: " << vehicle.getName() 
                      << " at " << directionToString(atDirection) << " direction" << std::endl;
            setLightState(atDirection, LightState::GREEN);
        } else {
            std::cout << "Vehicle " << vehicle.getName() 
                      << " arriving at " << directionToString(atDirection) << " direction" << std::endl;
        }
    }

private:
    // Helper method to convert Direction enum to string for printing
    std::string directionToString(Direction dir) const {
        switch (dir) {
            case Direction::NORTH: return "NORTH";
            case Direction::SOUTH: return "SOUTH";
            case Direction::EAST: return "EAST";
            case Direction::WEST: return "WEST";
            default: return "UNKNOWN";
        }
    }
};

// ControlSystem class to manage the simulation
class ControlSystem {
private:
    Intersection intersection;
    std::vector<std::unique_ptr<Vehicle>> vehicles;

public:
    // Method to add a vehicle to the system
    void addVehicle(std::unique_ptr<Vehicle> v) {
        vehicles.push_back(std::move(v));
    }
    
    // Method to run a simple test simulation
    void run_simple_test() {
        if (vehicles.size() >= 2) {
            // First vehicle arrives at NORTH direction
            intersection.checkVehicle(*vehicles[0], Direction::NORTH);
            
            // Second vehicle arrives at EAST direction
            intersection.checkVehicle(*vehicles[1], Direction::EAST);
        } else {
            std::cout << "Not enough vehicles for simple test. Need at least 2 vehicles." << std::endl;
        }
    }
};

int main() {
    std::cout << "Traffic simulation program initialized!" << std::endl;
    
    // Create an instance of ControlSystem
    ControlSystem controlSystem;
    
    // Create and add an Ambulance to the control system
    controlSystem.addVehicle(std::make_unique<Ambulance>("Emergency Unit 1"));
    
    // Create and add a Car to the control system
    controlSystem.addVehicle(std::make_unique<Car>("Honda Civic"));
    
    // Run the simple test
    std::cout << "\nRunning simple test simulation:" << std::endl;
    controlSystem.run_simple_test();
    
    return 0;
}
