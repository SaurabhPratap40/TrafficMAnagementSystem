#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <limits> // Required for numeric_limits
#include <iomanip> // For std::fixed, std::setprecision (if you use them)

using namespace std;

// --- Class Definitions ---
class Challan {
public:
    string reason;
    int fine_amount;
    string date;
};

class Vehicle {
public:
    string owner_name;
    string address;
    vector<Challan> challans;
};

// New: Struct for traffic booth data
struct BoothTraffic {
    long long vehicles_in;
    long long vehicles_out;
};

// --- Global Database ---
unordered_map<string, Vehicle> vehicle_database;
// Secondary map for efficient search by owner name
unordered_multimap<string, string> owner_reg_map; // Key: owner_name, Value: reg_number (can have multiple vehicles)

// Map to store traffic counts for various booths
unordered_map<string, BoothTraffic> traffic_booths;

const string DATA_FILE = "traffic_data.txt";
const string BOOTH_DATA_FILE = "traffic_booth_data.txt"; // New file for booth data

// --- Function Prototypes ---
void addRecord();
void searchByRegNumber();
void searchByOwnerName();
void showEmergencyInfo();
void saveData();
void loadData();

// New functions for Traffic Booths
void manageTrafficBooths();
void recordTrafficAtBooth();
void viewTrafficAtBooth();
void saveBoothData();
void loadBoothData();

// Helper functions for robust input (from previous suggestion)
string getLineInput(const string& prompt);
int getIntInput(const string& prompt);
long long getLongLongInput(const string& prompt); // For vehicle counts

// --- Main Function ---
int main() {
    loadData();      // Load existing vehicle data
    loadBoothData(); // Load existing booth data

    int choice;
    while (true) {
        cout << "\n--- Traffic Management System (Jalandhar) ---" << endl;
        cout << "1. Add Vehicle/Challan Record" << endl;
        cout << "2. Search by Registration Number" << endl;
        cout << "3. Search by Owner Name" << endl;
        cout << "4. Manage Traffic Control Booths" << endl;
        cout << "5. Show Emergency Contacts" << endl;
        cout << "6. Exit and Save" << endl;
        cout << "Enter your choice: ";

        choice = getIntInput(""); // Empty prompt as it's already printed

        switch (choice) {
            case 1:
                addRecord();
                break;
            case 2:
                searchByRegNumber();
                break;
            case 3:
                searchByOwnerName();
                break;
            case 4:
                manageTrafficBooths();
                break;
            case 5:
                showEmergencyInfo();
                break;
            case 6:
                saveData();
                saveBoothData();
                cout << "All data saved successfully. Exiting. 👋" << endl;
                return 0;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }
    return 0;
}

// --- Helper Input Functions ---
string getLineInput(const string& prompt) {
    string input;
    cout << prompt;
    getline(cin, input);
    return input;
}

int getIntInput(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cout << "Invalid input. Please enter a number." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Consume remaining newline
            return value;
        }
    }
}

long long getLongLongInput(const string& prompt) {
    long long value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value < 0) {
            cout << "Invalid input. Please enter a non-negative number." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Consume remaining newline
            return value;
        }
    }
}

// --- Function Implementations ---

void addRecord() {
    string reg_number = getLineInput("Enter Vehicle Registration Number: ");

    if (vehicle_database.find(reg_number) == vehicle_database.end()) {
        cout << "New vehicle detected. Please enter owner details." << endl;
        Vehicle new_vehicle;
        new_vehicle.owner_name = getLineInput("Enter Owner Name: ");
        new_vehicle.address = getLineInput("Enter Owner Address: ");
        vehicle_database[reg_number] = new_vehicle;
        owner_reg_map.insert({new_vehicle.owner_name, reg_number});
    }

    cout << "\n--- Adding Challan Details ---" << endl;
    Challan new_challan;
    new_challan.reason = getLineInput("Enter Violation Reason: ");
    new_challan.fine_amount = getIntInput("Enter Fine Amount: ");
    new_challan.date = getLineInput("Enter Date (DD-MM-YYYY): ");

    vehicle_database[reg_number].challans.push_back(new_challan);
    cout << "Challan added successfully for " << reg_number << "!" << endl;
}

void searchByRegNumber() {
    string reg_number = getLineInput("Enter Registration Number to search: ");

    auto it = vehicle_database.find(reg_number);

    if (it != vehicle_database.end()) {
        const Vehicle& vehicle = it->second;
        cout << "\n--- Vehicle Found ---" << endl;
        cout << "Registration Number: " << it->first << endl;
        cout << "Owner Name: " << vehicle.owner_name << endl;
        cout << "Owner Address: " << vehicle.address << endl;

        if (vehicle.challans.empty()) {
            cout << "No challans on record for this vehicle." << endl;
        } else {
            cout << "--- Challan History ---" << endl;
            for (const auto& challan : vehicle.challans) {
                cout << "  - Reason: " << challan.reason << endl;
                cout << "    Fine: Rs " << challan.fine_amount << endl;
                cout << "    Date: " << challan.date << endl;
            }
        }
    } else {
        cout << "Vehicle with registration number '" << reg_number << "' not found." << endl;
    }
}

void searchByOwnerName() {
    string owner_name = getLineInput("Enter Owner Name to search: ");
    bool found_any_vehicle = false;

    auto range = owner_reg_map.equal_range(owner_name);

    if (range.first == range.second) {
        cout << "No records found for owner '" << owner_name << "'." << endl;
    } else {
        cout << "\n--- Records Found for Owner: " << owner_name << " ---" << endl;
        for (auto it = range.first; it != range.second; ++it) {
            string reg_number = it->second;
            auto vehicle_it = vehicle_database.find(reg_number);
            if (vehicle_it != vehicle_database.end()) {
                found_any_vehicle = true;
                const Vehicle& vehicle = vehicle_it->second;
                cout << "\n  Registration Number: " << vehicle_it->first << endl;
                cout << "  Owner Name: " << vehicle.owner_name << endl;
                cout << "  Owner Address: " << vehicle.address << endl;
                if (!vehicle.challans.empty()) {
                    cout << "    Challan count: " << vehicle.challans.size() << endl;
                    cout << "    --- Challan History for this vehicle ---" << endl;
                    for (const auto& challan : vehicle.challans) {
                        cout << "     - Reason: " << challan.reason << endl;
                        cout << "       Fine: Rs " << challan.fine_amount << endl;
                        cout << "       Date: " << challan.date << endl;
                    }
                } else {
                    cout << "    No challans on record for this vehicle." << endl;
                }
            }
        }
    }
}

void showEmergencyInfo() {
    cout << "\n--- Emergency Contacts (Jalandhar) ---" << endl;
    cout << "Police Control Room: 112" << endl;
    cout << "Ambulance: 102 / 108" << endl;
    cout << "Civil Hospital: 0181-2255201" << endl;
    cout << "Patel Hospital: 0181-5241000" << endl;
    cout << "------------------------------------" << endl;
}

void saveData() {
    ofstream file(DATA_FILE);
    if (!file.is_open()) {
        cout << "Error: Could not open file for saving vehicle data." << endl;
        return;
    }

    for (const auto& pair : vehicle_database) {
        file << pair.first << endl; // Registration Number
        file << pair.second.owner_name << endl;
        file << pair.second.address << endl;
        file << pair.second.challans.size() << endl; // Number of challans
        for (const auto& challan : pair.second.challans) {
            file << challan.reason << endl;
            file << challan.fine_amount << endl;
            file << challan.date << endl;
        }
    }
    file.close();
}

void loadData() {
    ifstream file(DATA_FILE);
    if (!file.is_open()) {
        cout << "No existing vehicle data file found. Starting fresh for vehicles." << endl;
        return;
    }

    string reg_number;
    while (getline(file, reg_number)) {
        Vehicle vehicle;
        getline(file, vehicle.owner_name);
        getline(file, vehicle.address);

        int challan_count;
        file >> challan_count;
        file.ignore(numeric_limits<streamsize>::max(), '\n'); // Consume newline

        for (int i = 0; i < challan_count; ++i) {
            Challan challan;
            getline(file, challan.reason);
            file >> challan.fine_amount;
            file.ignore(numeric_limits<streamsize>::max(), '\n'); // Consume newline
            getline(file, challan.date);
            vehicle.challans.push_back(challan);
        }
        vehicle_database[reg_number] = vehicle;
        owner_reg_map.insert({vehicle.owner_name, reg_number}); // Populate owner_reg_map
    }
    file.close();
    cout << "Vehicle data loaded successfully from " << DATA_FILE << "." << endl;
}

// --- Traffic Booth Management Function Implementations ---

void manageTrafficBooths() {
    int choice;
    while (true) {
        cout << "\n--- Traffic Control Booth Management ---" << endl;
        cout << "1. Record Traffic at a Booth" << endl;
        cout << "2. View Traffic at a Booth" << endl;
        cout << "3. List All Booths and Their Traffic" << endl;
        cout << "4. Back to Main Menu" << endl;
        cout << "Enter your choice: ";
        choice = getIntInput("");

        switch (choice) {
            case 1:
                recordTrafficAtBooth();
                break;
            case 2:
                viewTrafficAtBooth();
                break;
            case 3: {
                cout << "\n--- All Traffic Booths ---" << endl;
                if (traffic_booths.empty()) {
                    cout << "No traffic booth data recorded yet." << endl;
                } else {
                    for (const auto& pair : traffic_booths) {
                        cout << "Booth: " << pair.first
                             << " | Vehicles In: " << pair.second.vehicles_in
                             << " | Vehicles Out: " << pair.second.vehicles_out << endl;
                    }
                }
                break;
            }
            case 4:
                return; // Go back to the main menu
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }
}

void recordTrafficAtBooth() {
    string booth_name = getLineInput("Enter Booth Name (e.g., Jalandhar Bypass, Phagwara Gate): ");

    int traffic_type = getIntInput("Enter Traffic Type (1 for Inbound, 2 for Outbound): ");

    long long count = getLongLongInput("Enter number of vehicles: ");

    // Ensure the booth exists in the map, initialize if new
    if (traffic_booths.find(booth_name) == traffic_booths.end()) {
        traffic_booths[booth_name] = {0, 0}; // Initialize if new
    }

    if (traffic_type == 1) {
        traffic_booths[booth_name].vehicles_in += count;
        cout << count << " vehicles recorded as inbound at " << booth_name << "." << endl;
    } else if (traffic_type == 2) {
        traffic_booths[booth_name].vehicles_out += count;
        cout << count << " vehicles recorded as outbound at " << booth_name << "." << endl;
    } else {
        cout << "Invalid traffic type. Please enter 1 for Inbound or 2 for Outbound." << endl;
    }
}

void viewTrafficAtBooth() {
    string booth_name = getLineInput("Enter Booth Name to view traffic: ");

    auto it = traffic_booths.find(booth_name);
    if (it != traffic_booths.end()) {
        cout << "\n--- Traffic at " << booth_name << " ---" << endl;
        cout << "Vehicles In: " << it->second.vehicles_in << endl;
        cout << "Vehicles Out: " << it->second.vehicles_out << endl;
    } else {
        cout << "Traffic booth '" << booth_name << "' not found." << endl;
    }
}

// --- File I/O for Booth Data ---
void saveBoothData() {
    ofstream file(BOOTH_DATA_FILE);
    if (!file.is_open()) {
        cout << "Error: Could not open booth data file for saving." << endl;
        return;
    }

    for (const auto& pair : traffic_booths) {
        file << pair.first << endl; // Booth Name
        file << pair.second.vehicles_in << endl;
        file << pair.second.vehicles_out << endl;
    }
    file.close();
}

void loadBoothData() {
    ifstream file(BOOTH_DATA_FILE);
    if (!file.is_open()) {
        cout << "No existing booth data file found. Starting fresh for booths." << endl;
        return;
    }

    string booth_name;
    while (getline(file, booth_name)) {
        BoothTraffic booth_traffic;
        file >> booth_traffic.vehicles_in;
        file >> booth_traffic.vehicles_out;
        file.ignore(numeric_limits<streamsize>::max(), '\n'); // Consume newline

        traffic_booths[booth_name] = booth_traffic;
    }
    file.close();
    cout << "Booth data loaded successfully from " << BOOTH_DATA_FILE << "." << endl;
}