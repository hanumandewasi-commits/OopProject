#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

// ============================================================
// CLASS 1: Student
// Stores basic student details and monthly mess usage.
// ============================================================
class Student {
private:
    int rollNo;
    string name;
    int roomNumber;       // -1 means no room allotted / vacated
    int daysPresent;      // Number of days student ate in mess
    double extraCharges;  // Cost of extra items (snacks, cold drinks, etc.)

public:
    // Default Constructor
    Student() {
        rollNo = 0;
        name = "";
        roomNumber = -1;
        daysPresent = 0;
        extraCharges = 0.0;
    }

    // Parameterized Constructor
    Student(int r, string n, int rm, int days, double extra) {
        rollNo = r;
        name = n;
        roomNumber = rm;
        daysPresent = days;
        extraCharges = extra;
    }

    // Getters
    int getRollNo() const { return rollNo; }
    string getName() const { return name; }
    int getRoomNumber() const { return roomNumber; }
    int getDaysPresent() const { return daysPresent; }
    double getExtraCharges() const { return extraCharges; }

    // Setter
    void setRoomNumber(int rm) { roomNumber = rm; }
};

// ============================================================
// CLASS 2: Room (Resource-Owning Class)
// Dynamically allocates an array of occupant names using 'new'
// based on room type: Single (1), Double (2), Triple (3).
// Implements Copy Constructor, Copy Assignment Operator, and
// Destructor to ensure safe DEEP COPY (no shallow-copy bugs).
// ============================================================
class Room {
private:
    int roomNumber;
    string roomType;      // "Single", "Double", or "Triple"
    int capacity;         // 1, 2, or 3
    int currentCount;     // How many students currently live here
    string* occupants;    // Pointer to dynamically allocated array of names

public:
    // Default Constructor (needed for Array of Room objects)
    Room() {
        roomNumber = 0;
        roomType = "None";
        capacity = 0;
        currentCount = 0;
        occupants = nullptr;
    }

    // Parameterized Constructor: allocates dynamic array using 'new'
    Room(int num, string type) {
        roomNumber = num;
        roomType = type;
        currentCount = 0;

        if (type == "Single") {
            capacity = 1;
        } else if (type == "Double") {
            capacity = 2;
        } else {
            capacity = 3;
            roomType = "Triple";
        }

        // Dynamic memory allocation based on room capacity
        occupants = new string[capacity];
    }

    // COPY CONSTRUCTOR (Deep Copy)
    // Creates a brand-new array in memory so modifying the copy
    // NEVER affects the original room.
    Room(const Room& other) {
        roomNumber = other.roomNumber;
        roomType = other.roomType;
        capacity = other.capacity;
        currentCount = other.currentCount;

        if (capacity > 0 && other.occupants != nullptr) {
            occupants = new string[capacity]; // Allocate separate memory
            for (int i = 0; i < currentCount; i++) {
                occupants[i] = other.occupants[i]; // Copy each name
            }
        } else {
            occupants = nullptr;
        }
    }

    // COPY ASSIGNMENT OPERATOR (Deep Copy)
    // Handles assigning one Room object to another (e.g., rooms[0] = Room(101, "Single")).
    Room& operator=(const Room& other) {
        if (this == &other) {
            return *this; // Protect against self-assignment
        }

        // Free existing memory first to avoid memory leaks
        delete[] occupants;

        roomNumber = other.roomNumber;
        roomType = other.roomType;
        capacity = other.capacity;
        currentCount = other.currentCount;

        if (capacity > 0 && other.occupants != nullptr) {
            occupants = new string[capacity];
            for (int i = 0; i < currentCount; i++) {
                occupants[i] = other.occupants[i];
            }
        } else {
            occupants = nullptr;
        }

        return *this;
    }

    // DESTRUCTOR
    // Releases dynamically allocated memory when a Room object is destroyed.
    ~Room() {
        delete[] occupants;
        occupants = nullptr;
    }

    // Getters
    int getRoomNumber() const { return roomNumber; }
    string getRoomType() const { return roomType; }
    int getCapacity() const { return capacity; }
    int getCurrentCount() const { return currentCount; }
    const string* getArrayAddress() const { return occupants; }

    string getOccupant(int index) const {
        if (index >= 0 && index < currentCount) {
            return occupants[index];
        }
        return "";
    }

    bool isFull() const {
        return currentCount >= capacity;
    }

    // Add a student's name to this room
    bool addOccupant(const string& studentName) {
        if (isFull()) {
            return false;
        }
        occupants[currentCount] = studentName;
        currentCount++;
        return true;
    }

    // Remove a student's name from this room
    bool removeOccupant(const string& studentName) {
        int foundIndex = -1;
        for (int i = 0; i < currentCount; i++) {
            if (occupants[i] == studentName) {
                foundIndex = i;
                break;
            }
        }
        if (foundIndex == -1) {
            return false;
        }

        // Shift remaining names left to fill the gap
        for (int i = foundIndex; i < currentCount - 1; i++) {
            occupants[i] = occupants[i + 1];
        }
        currentCount--;
        return true;
    }

    // Modify an occupant slot (used in Deep Copy demonstration)
    void updateOccupantAt(int index, const string& newName) {
        if (index >= 0 && index < currentCount) {
            occupants[index] = newName;
        }
    }

    // Display room status on console
    void display() const {
        cout << "Room " << roomNumber
             << " [" << setw(6) << left << roomType << "] "
             << "(" << currentCount << "/" << capacity << " occupied) -> ";

        if (currentCount == 0) {
            cout << "Vacant";
        } else {
            for (int i = 0; i < currentCount; i++) {
                cout << occupants[i];
                if (i < currentCount - 1) cout << ", ";
            }
        }
        cout << endl;
    }
};

// ============================================================
// CLASS 3: MessBill
// Computes and formats the monthly mess bill for a student.
// Formula: Total = (Days Present * Daily Rate) + Extra Charges
// ============================================================
class MessBill {
private:
    int rollNo;
    string studentName;
    int roomNumber;
    int daysPresent;
    double dailyRate;
    double baseMessCharge;
    double extraCharges;
    double totalBill;

public:
    // Default Constructor
    MessBill() {
        rollNo = 0;
        studentName = "";
        roomNumber = -1;
        daysPresent = 0;
        dailyRate = 150.0;
        baseMessCharge = 0.0;
        extraCharges = 0.0;
        totalBill = 0.0;
    }

    // Parameterized Constructor: calculates bill from a Student object
    MessBill(const Student& s, double rate = 150.0) {
        rollNo = s.getRollNo();
        studentName = s.getName();
        roomNumber = s.getRoomNumber();
        daysPresent = s.getDaysPresent();
        dailyRate = rate;
        extraCharges = s.getExtraCharges();
        baseMessCharge = daysPresent * dailyRate;
        totalBill = baseMessCharge + extraCharges;
    }

    double getTotalBill() const { return totalBill; }

    // Print bill to console
    void display() const {
        cout << "----------------------------------------" << endl;
        cout << "Student Name : " << studentName << " (Roll No: " << rollNo << ")" << endl;
        cout << "Room Number  : " << roomNumber << endl;
        cout << fixed << setprecision(2);
        cout << "Days Present : " << daysPresent << " days @ Rs. " << dailyRate << "/day" << endl;
        cout << "Base Mess Fee: Rs. " << baseMessCharge << endl;
        cout << "Extra Items  : Rs. " << extraCharges << endl;
        cout << "TOTAL BILL   : Rs. " << totalBill << endl;
        cout << "----------------------------------------" << endl;
    }

    // Write bill to a text file
    void writeToFile(ofstream& out) const {
        out << "----------------------------------------" << endl;
        out << "Student Name : " << studentName << " (Roll No: " << rollNo << ")" << endl;
        out << "Room Number  : " << roomNumber << endl;
        out << fixed << setprecision(2);
        out << "Days Present : " << daysPresent << " days @ Rs. " << dailyRate << "/day" << endl;
        out << "Base Mess Fee: Rs. " << baseMessCharge << endl;
        out << "Extra Items  : Rs. " << extraCharges << endl;
        out << "TOTAL BILL   : Rs. " << totalBill << endl;
        out << "----------------------------------------" << endl;
    }
};

// ============================================================
// CLASS 4: Hostel
// Manages the array of Room objects and array of Student objects,
// plus allotment, vacating, transfer, deep-copy demo, mess bills,
// and file saving.
// ============================================================
class Hostel {
private:
    static const int MAX_ROOMS = 6;
    static const int MAX_STUDENTS = 20;

    Room rooms[MAX_ROOMS];          // Array of Room objects
    Student students[MAX_STUDENTS]; // Array of Student objects
    int roomCount;
    int studentCount;
    double dailyMessRate;

    // Helper: find room index by room number (-1 if not found)
    int findRoomIndex(int roomNo) const {
        for (int i = 0; i < roomCount; i++) {
            if (rooms[i].getRoomNumber() == roomNo) {
                return i;
            }
        }
        return -1;
    }

    // Helper: find student index by roll number (-1 if not found)
    int findStudentIndex(int rollNo) const {
        for (int i = 0; i < studentCount; i++) {
            if (students[i].getRollNo() == rollNo) {
                return i;
            }
        }
        return -1;
    }

public:
    // Constructor: sets up 6 sample hostel rooms (Single, Double, Triple)
    Hostel() {
        roomCount = 6;
        studentCount = 0;
        dailyMessRate = 150.0; // Rs. 150 per day

        rooms[0] = Room(101, "Single");
        rooms[1] = Room(102, "Single");
        rooms[2] = Room(201, "Double");
        rooms[3] = Room(202, "Double");
        rooms[4] = Room(301, "Triple");
        rooms[5] = Room(302, "Triple");
    }

    // 1. Display all rooms and their occupants
    void displayAllRooms() const {
        cout << "\n========= CURRENT HOSTEL ROOM STATUS =========" << endl;
        for (int i = 0; i < roomCount; i++) {
            rooms[i].display();
        }
        cout << "==============================================\n" << endl;
    }

    // 2. Allot a room to a new student
    void allotRoom() {
        if (studentCount >= MAX_STUDENTS) {
            cout << "Hostel student limit reached!" << endl;
            return;
        }

        int rollNo, roomNo, days;
        double extra;
        string name;

        cout << "\n--- Allot Room to Student ---" << endl;
        cout << "Enter Roll Number: ";
        cin >> rollNo;

        if (findStudentIndex(rollNo) != -1) {
            cout << "Error: A student with Roll No " << rollNo << " already exists." << endl;
            return;
        }

        cin.ignore(); // Clear leftover newline before getline
        cout << "Enter Student Name: ";
        getline(cin, name);

        cout << "Enter Room Number (101, 102, 201, 202, 301, 302): ";
        cin >> roomNo;

        int rIdx = findRoomIndex(roomNo);
        if (rIdx == -1) {
            cout << "Error: Room " << roomNo << " does not exist." << endl;
            return;
        }
        if (rooms[rIdx].isFull()) {
            cout << "Error: Room " << roomNo << " is already full!" << endl;
            return;
        }

        cout << "Enter Days Present in Mess (0-31): ";
        cin >> days;
        cout << "Enter Extra Mess Charges (Rs.): ";
        cin >> extra;

        // Add student to room and save Student object
        rooms[rIdx].addOccupant(name);
        students[studentCount] = Student(rollNo, name, roomNo, days, extra);
        studentCount++;

        cout << "Success: " << name << " has been allotted Room " << roomNo << "." << endl;
    }

    // 3. Vacate a student from their current room
    void vacateRoom() {
        int rollNo;
        cout << "\n--- Vacate Room ---" << endl;
        cout << "Enter Student Roll Number to vacate: ";
        cin >> rollNo;

        int sIdx = findStudentIndex(rollNo);
        if (sIdx == -1 || students[sIdx].getRoomNumber() == -1) {
            cout << "Error: Active hostel student not found." << endl;
            return;
        }

        int oldRoomNo = students[sIdx].getRoomNumber();
        int rIdx = findRoomIndex(oldRoomNo);

        if (rIdx != -1) {
            rooms[rIdx].removeOccupant(students[sIdx].getName());
        }
        students[sIdx].setRoomNumber(-1);

        cout << "Success: " << students[sIdx].getName()
             << " has vacated Room " << oldRoomNo << "." << endl;
    }

    // 4. Transfer a student from one room to another
    void transferStudent() {
        int rollNo, targetRoomNo;
        cout << "\n--- Transfer Student Between Rooms ---" << endl;
        cout << "Enter Student Roll Number: ";
        cin >> rollNo;

        int sIdx = findStudentIndex(rollNo);
        if (sIdx == -1 || students[sIdx].getRoomNumber() == -1) {
            cout << "Error: Active hostel student not found." << endl;
            return;
        }

        int oldRoomNo = students[sIdx].getRoomNumber();
        cout << students[sIdx].getName() << " is currently in Room " << oldRoomNo << "." << endl;
        cout << "Enter New Room Number: ";
        cin >> targetRoomNo;

        if (targetRoomNo == oldRoomNo) {
            cout << "Student is already in Room " << targetRoomNo << "." << endl;
            return;
        }

        int newIdx = findRoomIndex(targetRoomNo);
        if (newIdx == -1) {
            cout << "Error: Target room " << targetRoomNo << " does not exist." << endl;
            return;
        }
        if (rooms[newIdx].isFull()) {
            cout << "Error: Target room " << targetRoomNo << " is full." << endl;
            return;
        }

        int oldIdx = findRoomIndex(oldRoomNo);
        string studentName = students[sIdx].getName();

        // Remove from old room and add to new room
        rooms[oldIdx].removeOccupant(studentName);
        rooms[newIdx].addOccupant(studentName);
        students[sIdx].setRoomNumber(targetRoomNo);

        cout << "Success: " << studentName << " transferred from Room "
             << oldRoomNo << " to Room " << targetRoomNo << "." << endl;
    }

    // 5. Demonstrate Deep Copy (Copy Constructor + Destructor safety)
    void demonstrateDeepCopy() {
        int roomNo;
        cout << "\n========= DEEP COPY DEMONSTRATION =========" << endl;
        cout << "Enter an occupied Room Number to copy for a Transfer Plan: ";
        cin >> roomNo;

        int rIdx = findRoomIndex(roomNo);
        if (rIdx == -1 || rooms[rIdx].getCurrentCount() == 0) {
            cout << "Error: Please choose a valid room that has at least 1 occupant." << endl;
            return;
        }

        // Invokes Room's COPY CONSTRUCTOR to create an independent copy
        Room transferPlanCopy(rooms[rIdx]);

        cout << "\n1) Immediately after copying Room " << roomNo << ":" << endl;
        cout << "   Original Room Array Address : " << rooms[rIdx].getArrayAddress() << endl;
        cout << "   Copied Room Array Address   : " << transferPlanCopy.getArrayAddress()
             << " (Different memory!)" << endl;

        cout << "\n2) Modifying ONLY the Copied Room (simulating a transfer plan)..." << endl;
        transferPlanCopy.updateOccupantAt(0, "Test_Transfer_Student");

        cout << "\n3) Comparing Original Room vs Copied Room after modification:" << endl;
        cout << "   Original -> ";
        rooms[rIdx].display();
        cout << "   Copy     -> ";
        transferPlanCopy.display();

        cout << "\nResult: Original room remained completely unchanged!" << endl;
        cout << "When this function ends, transferPlanCopy's destructor safely frees" << endl;
        cout << "only its own memory without corrupting the original room." << endl;
        cout << "===========================================\n" << endl;
    }

    // 6. Generate Monthly Mess Bills for all active occupants & save to file
    void generateMessBills() const {
        cout << "\n========= MONTHLY MESS BILLS =========" << endl;
        ofstream outFile("sample_mess_bills.txt");
        if (outFile.is_open()) {
            outFile << "========================================" << endl;
            outFile << "      HOSTEL MONTHLY MESS BILLS         " << endl;
            outFile << "   Daily Mess Rate: Rs. " << fixed << setprecision(2)
                    << dailyMessRate << "/day" << endl;
            outFile << "========================================\n" << endl;
        }

        MessBill bills[MAX_STUDENTS]; // Array of MessBill objects
        int billCount = 0;
        double grandTotal = 0.0;

        for (int i = 0; i < studentCount; i++) {
            if (students[i].getRoomNumber() != -1) {
                bills[billCount] = MessBill(students[i], dailyMessRate);
                bills[billCount].display();

                if (outFile.is_open()) {
                    bills[billCount].writeToFile(outFile);
                }

                grandTotal += bills[billCount].getTotalBill();
                billCount++;
            }
        }

        if (billCount == 0) {
            cout << "No active occupants found to bill." << endl;
            if (outFile.is_open()) {
                outFile << "No active occupants found." << endl;
            }
        } else {
            cout << fixed << setprecision(2);
            cout << "Total Active Students Billed : " << billCount << endl;
            cout << "Grand Total Mess Collection  : Rs. " << grandTotal << endl;

            if (outFile.is_open()) {
                outFile << "\nTotal Active Students Billed : " << billCount << endl;
                outFile << "Grand Total Mess Collection  : Rs. " << fixed << setprecision(2)
                        << grandTotal << endl;
            }
            cout << "Saved copy of bills to 'sample_mess_bills.txt'." << endl;
        }

        if (outFile.is_open()) {
            outFile.close();
        }
        cout << "======================================\n" << endl;
    }

    // 7. Save current hostel room allotment to allotment.txt
    void saveAllotmentToFile() const {
        ofstream outFile("allotment.txt");
        if (!outFile.is_open()) {
            cout << "Error: Could not open 'allotment.txt' for writing." << endl;
            return;
        }

        outFile << "==============================================" << endl;
        outFile << "         HOSTEL ROOM ALLOTMENT REPORT         " << endl;
        outFile << "==============================================" << endl;

        for (int i = 0; i < roomCount; i++) {
            outFile << "Room " << rooms[i].getRoomNumber()
                    << " | Type: " << setw(6) << left << rooms[i].getRoomType()
                    << " | Occupied: " << rooms[i].getCurrentCount()
                    << "/" << rooms[i].getCapacity()
                    << " | Occupants: ";

            if (rooms[i].getCurrentCount() == 0) {
                outFile << "Vacant";
            } else {
                for (int j = 0; j < rooms[i].getCurrentCount(); j++) {
                    outFile << rooms[i].getOccupant(j);
                    if (j < rooms[i].getCurrentCount() - 1) outFile << ", ";
                }
            }
            outFile << endl;
        }

        outFile << "==============================================" << endl;
        outFile.close();

        cout << "Success: Current allotment saved to 'allotment.txt'." << endl;
    }
};

// ============================================================
// MAIN FUNCTION (Menu-Driven Console App)
// ============================================================
int main() {
    Hostel hostel;
    int choice;

    do {
        cout << "\n===== HOSTEL ROOM ALLOTMENT & MESS BILLING =====" << endl;
        cout << "1. Display All Rooms" << endl;
        cout << "2. Allot Room to Student" << endl;
        cout << "3. Vacate Room" << endl;
        cout << "4. Transfer Student Between Rooms" << endl;
        cout << "5. Demonstrate Deep Copy (Transfer Plan)" << endl;
        cout << "6. Generate Monthly Mess Bills" << endl;
        cout << "7. Save Current Allotment to allotment.txt" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            // Handle invalid non-numeric input gracefully
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a number." << endl;
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1:
                hostel.displayAllRooms();
                break;
            case 2:
                hostel.allotRoom();
                break;
            case 3:
                hostel.vacateRoom();
                break;
            case 4:
                hostel.transferStudent();
                break;
            case 5:
                hostel.demonstrateDeepCopy();
                break;
            case 6:
                hostel.generateMessBills();
                break;
            case 7:
                hostel.saveAllotmentToFile();
                break;
            case 0:
                cout << "Exiting program. Goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 0);

    return 0;
}