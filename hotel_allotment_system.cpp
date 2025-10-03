#include<iostream>
#include<string.h>
#include<cstdlib>
#include<algorithm>
#define max 100

using namespace std;

// Forward Declarations
void manageRooms();
int dateToInteger(const char* dateStr);

// --- Customer Class: Encapsulation of Customer data ---
class Customer
{
public:
    char name[100];
    char address[100];
    char phone[12];
    char from_date[20];
    char to_date[20];
    float payment_advance;
    int booking_id;
    int priority_level;
};


// --- Room Class: Encapsulation of Room state and methods ---
class Room
{
public:
    char type;
    char stype;
    char ac;
    int roomNumber;
    int rent;
    int status; // 0: Available, 1: Reserved
    char modification_status[10];

    class Customer cust;
    class Room addRoom(int);
    void searchRoom(int);
    void displayRoom(Room);
};


// --- Global Declarations ---
class Room rooms[max];
int count = 0; // Tracks room inventory size


// Converts a date string (DD/MM/YYYY) to an integer (YYYYMMDD) for comparison.
int dateToInteger(const char* dateStr) {
    if (strlen(dateStr) < 10) return 0;
    int day, month, year;
    sscanf(dateStr, "%d/%d/%d", &day, &month, &year);
    return year * 10000 + month * 100 + day;
}

// Checks if a new booking's dates conflict with an existing reservation in the room.
bool isConflict(int roomIndex, const char* newFrom, const char* newTo) {
    if (rooms[roomIndex].status == 0) return false;

    int existingFrom = dateToInteger(rooms[roomIndex].cust.from_date);
    int existingTo = dateToInteger(rooms[roomIndex].cust.to_date);
    int newFromInt = dateToInteger(newFrom);
    int newToInt = dateToInteger(newTo);

    return (newFromInt <= existingTo && newToInt >= existingFrom);
}


// Adds a new room to the inventory array.
Room Room::addRoom(int rno)
{
    class Room room;
    room.roomNumber = rno;
    cout << "\nType AC/Non-AC (A/N) : ";
    cin >> room.ac;
    cout << "\nType Comfort (S/N) : ";
    cin >> room.type;
    cout << "\nType Size (B/S) : ";
    cin >> room.stype;
    cout << "\nDaily Rent : ";
    cin >> room.rent;
    room.status = 0;
    strcpy(room.modification_status, "NONE");

    cout << "\n Room Added Successfully!";

    cin.ignore(10000, '\n'); 
    cout << "\nPress ENTER to continue...";
    cin.get();

    return room;
}

// Searches the inventory by room number and displays status.
void Room::searchRoom(int rno)
{
    int i, found = 0;
    for (i = 0; i < ::count; i++) 
    {
        if (rooms[i].roomNumber == rno)
        {
            found = 1;
            break;
        }
    }
    if (found == 1)
    {
        cout << "Room Details\n";
        if (rooms[i].status == 1)
        {
            cout << "\nRoom is Reserved (Status: " << rooms[i].modification_status << ")";
        }
        else
        {
            cout << "\nRoom is available";
        }
        displayRoom(rooms[i]);
    }
    else
    {
        cout << "\nRoom not found";
    }
    cin.ignore(10000, '\n'); 
    cout << "\nPress ENTER to continue...";
    cin.get();
}

// Prints the physical characteristics and customer priority of a room.
void Room::displayRoom(Room tempRoom)
{
    cout << "\nRoom Number: \t" << tempRoom.roomNumber;
    cout << "\nType AC/Non-AC (A/N) " << tempRoom.ac;
    cout << "\nType Comfort (S/N) " << tempRoom.type;
    cout << "\nType Size (B/S) " << tempRoom.stype;
    cout << "\nRent: " << tempRoom.rent;
    cout << "\nCustomer Priority: " << tempRoom.cust.priority_level;
}


// --- Hotel Management Class: Uses Inheritance for access (protected Room) ---
class HotelMgnt : protected Room
{
private:
    // Helper to find room by number
    int findRoomIndex(int rno) {
        for(int i = 0; i < ::count; i++) {
            if (rooms[i].roomNumber == rno) return i;
        }
        return -1;
    }

public:
    void checkIn();
    void getAvailRoom();
    void searchCustomer(char *);
    void checkOut(int);
    void modifyBooking(int rno);
    void guestSummaryReport();
};

// Prints a detailed utilization report of all rooms.
void HotelMgnt::guestSummaryReport() {
    if (::count == 0) { 
        cout << "\n Inventory Empty!";
    }
    cout << "\n--- RESOURCE UTILIZATION REPORT --- (Data Structures & Metrics)\n";
    int reservedCount = 0;
    for (int i = 0; i < ::count; i++) 
    {
        if (rooms[i].status == 1) 
        {
            reservedCount++;
            cout << "\n Customer: " << rooms[i].cust.name;
            cout << "\n Room: " << rooms[i].roomNumber;
            cout << "\n Priority: " << rooms[i].cust.priority_level;
            cout << "\n Status: " << rooms[i].modification_status;
            cout << "\n---------------------------------------";
        }
    }
    cout << "\n\nTotal Rooms: " << ::count;
    cout << "\nReserved: " << reservedCount;
    cout << "\nUtilization Rate: " << (::count > 0 ? (reservedCount * 100.0 / ::count) : 0.0) << "%";
    
    cin.ignore(10000, '\n'); 
    cout << "\nPress ENTER to continue...";
    cin.get();
}

// Handles the check-in process, including scheduling and priority input.
void HotelMgnt::checkIn()
{
    int i, found = 0, rno;
    cout << "\nEnter Room number : ";
    cin >> rno;
    i = findRoomIndex(rno);
    found = (i != -1);

    if (found)
    {
        if (rooms[i].status == 1)
        {
            cout << "\nRoom is currently RESERVED.";
            if (isConflict(i, rooms[i].cust.from_date, rooms[i].cust.to_date)) {
                cout << "\n--- SCHEDULING CONFLICT DETECTED ---";
                cout << "\nExisting Priority: " << rooms[i].cust.priority_level;
                cout << "\nCannot book. Please use the modification menu.";
            }
        }
        else
        {
            cout << "\nEnter booking id: ";
            cin >> rooms[i].cust.booking_id;
            cout << "\nEnter Customer Name (First Name): ";
            cin >> rooms[i].cust.name;
            cout << "\nEnter Priority Level (1=Highest, 5=Lowest): "; 
            cin >> rooms[i].cust.priority_level; 
            cout << "\nEnter Address (only city): ";
            cin >> rooms[i].cust.address;
            cout << "\nEnter Phone: ";
            cin >> rooms[i].cust.phone;
            cout << "\nEnter From Date (DD/MM/YYYY): ";
            cin >> rooms[i].cust.from_date;
            cout << "\nEnter to Date (DD/MM/YYYY): ";
            cin >> rooms[i].cust.to_date;
            cout << "\nEnter Advance Payment: ";
            cin >> rooms[i].cust.payment_advance;
            
            rooms[i].status = 1; 
            strcpy(rooms[i].modification_status, "CONFIRMED");
            cout << "\n Customer Checked-in Successfully (Priority " << rooms[i].cust.priority_level << ")!";
        }
    } else {
        cout << "\nRoom not found.";
    }
    cin.ignore(10000, '\n'); 
    cout << "\nPress ENTER to continue...";
    cin.get();
}

// Displays available rooms, sorted by rent (upgrade suggestion).
void HotelMgnt::getAvailRoom()
{
    int found = 0;
    cout << "\n--- REAL-TIME AVAILABILITY CHECK ---";
    
    // Uses sort to implement a recommendation strategy (Optimal resource use)
    sort(rooms, rooms + ::count, [](const Room& a, const Room& b) {
        return a.rent > b.rent;
    });

    for (int i = 0; i < ::count; i++) 
    {
        if (rooms[i].status == 0) 
        {
            displayRoom(rooms[i]);
            cout << "\n\nPress enter for next available room";
            found = 1;
            
            cin.ignore(10000, '\n'); 
            cin.get();
        }
    }
    if (found == 0)
    {
        cout << "\nAll rooms are reserved.";
    }
    cin.ignore(10000, '\n'); 
    cout << "\nPress ENTER to continue...";
    cin.get();
}

// Searches current reservations for a customer by name.
void HotelMgnt::searchCustomer(char *pname)
{
    int found = 0;
    for (int i = 0; i < ::count; i++) 
    {
        if (rooms[i].status == 1 && strcmp(rooms[i].cust.name, pname) == 0)
        {
            cout << "\nCustomer Name: " << rooms[i].cust.name;
            cout << "\nRoom Number: " << rooms[i].roomNumber;
            cout << "\nPriority: " << rooms[i].cust.priority_level;
            cout << "\nBooking Status: " << rooms[i].modification_status;
            cout << "\n\nPress enter for next record";
            found = 1;
        }
    }
    if (found == 0)
    {
        cout << "\nPerson not found.";
    }
    cin.ignore(10000, '\n'); 
    cout << "\nPress ENTER to continue...";
    cin.get();
}

// Handles check-out, cancellation, and room release.
void HotelMgnt::checkOut(int roomNum)
{
    int i = findRoomIndex(roomNum);

    if (i != -1 && rooms[i].status == 1)
    {
        int days;
        float billAmount = 0;
        cout << "\nEnter Number of Days Stayed:\t";
        cin >> days;
        billAmount = days * rooms[i].rent;
        cout << "\n\t######## CheckOut Details (CANCELLATION) ########\n";
        cout << "\nCustomer Name : " << rooms[i].cust.name;
        cout << "\nTotal Amount Due : " << billAmount << " /";
        cout << "\n*** Total Payable: " << billAmount - rooms[i].cust.payment_advance << "/ only";
        
        rooms[i].status = 0; 
        strcpy(rooms[i].modification_status, "CLEANING");
        cout << "\nRoom " << roomNum << " successfully checked out.";
    } else {
        cout << "\nRoom not found or not reserved.";
    }
    cin.ignore(10000, '\n'); 
    cout << "\nPress ENTER to continue...";
    cin.get();
}

// Implements booking modification (upgrade/priority change).
void HotelMgnt::modifyBooking(int rno) {
    int i = findRoomIndex(rno);
    if (i == -1 || rooms[i].status == 0) {
        cout << "\nRoom not found or not currently reserved.";
        cin.ignore(10000, '\n'); 
        cout << "\nPress ENTER to continue...";
        cin.get();
        return;
    }

    int opt;
    cout << "\n--- Booking Modification for Room " << rno << " ---";
    cout << "\n1. Upgrade Room Type (Higher Rent)";
    cout << "\n2. Change Priority Level";
    cout << "\nEnter option: ";
    cin >> opt;

    cin.ignore(10000, '\n'); 

    if (opt == 1) {
        rooms[i].rent += 50; 
        strcpy(rooms[i].modification_status, "UPGRADED");
        cout << "\nRoom upgraded! New Rent: " << rooms[i].rent;
    } else if (opt == 2) {
        int newPriority;
        cout << "\nEnter NEW Priority Level (1=Highest): ";
        cin >> newPriority;
        rooms[i].cust.priority_level = newPriority;
        strcpy(rooms[i].modification_status, "PRIORITY_CHANGED");
        cout << "\nPriority level updated successfully.";
    } else {
        cout << "\nInvalid option.";
    }

    cin.ignore(10000, '\n'); 
    cout << "\nPress ENTER to continue...";
    cin.get();
}


// Sub-menu for managing room inventory.
void manageRooms()
{
    class Room room;
    int opt, rno, i, flag = 0;
    do
    {
        system("clear");
        cout << "\n### Manage Rooms ###";
        cout << "\n1. Add Room";
        cout << "\n2. Search Room";
        cout << "\n3. Modify Existing Booking (Upgrades/Priority)";
        cout << "\n4. Back to Main Menu";
        cout << "\n\nEnter Option: ";
        cin >> opt;

        cin.ignore(10000, '\n'); 

        switch (opt)
        {
        case 1:
            cout << "\nEnter Room Number: ";
            cin >> rno;
            flag = 0;
            for (i = 0; i < ::count; i++) 
            {
                if (rooms[i].roomNumber == rno)
                {
                    flag = 1;
                }
            }
            if (flag == 1)
            {
                cout << "\nRoom Number is Present. Please enter unique Number";
                
                cout << "\nPress ENTER to continue...";
                cin.get();
            }
            else
            {
                rooms[::count] = room.addRoom(rno); 
                ::count++; 
            }
            break;
        case 2:
            cout << "\nEnter room number: ";
            cin >> rno;
            room.searchRoom(rno);
            break;
        case 3:
            cout << "\nEnter room number to modify: ";
            cin >> rno;
            HotelMgnt hm;
            hm.modifyBooking(rno);
            break;
        case 4:
            break;
        default:
            cout << "\nPlease Enter correct option";
            cout << "\nPress ENTER to continue...";
            cin.get();
            break;
        }
    } while (opt != 4);
}


// --- Main Program ---
int main()
{
    class HotelMgnt hm;
    int opt, rno;
    char pname[100];

    system("clear");

    do
    {
        system("clear");
        cout << "######## Hotel Allotment System (OOP & Scheduling) #########\n";
        cout << "\n1. Manage Rooms (Inventory/Modifications)";
        cout << "\n2. Check-In Room (Conflict & Priority Assignment)";
        cout << "\n3. Available Rooms (Real-Time Check & Upgrade Suggestion)";
        cout << "\n4. Search Customer";
        cout << "\n5. Check-Out Room (Cancellation Logic)";
        cout << "\n6. Guest Summary Report (Utilization Metrics)";
        cout << "\n7. Exit";
        cout << "\n\nEnter Option: ";
        cin >> opt;

        if (opt >= 1 && opt <= 7) {
             cin.ignore(10000, '\n'); 
        }

        switch (opt)
        {
        case 1:
            manageRooms();
            break;
        case 2:
            if (::count == 0) 
            {
                cout << "\nRooms data is not available. Please add the rooms first.";
                cout << "\nPress ENTER to continue...";
                cin.get();
            }
            else
                hm.checkIn();
            break;
        case 3:
            if (::count == 0) 
            {
                cout << "\nRooms data is not available. Please add the rooms first.";
                cout << "\nPress ENTER to continue...";
                cin.get();
            }
            else
                hm.getAvailRoom();
            break;
        case 4:
            if (::count == 0) 
            {
                cout << "\nRooms are not available. Please add the rooms first.";
                cout << "\nPress ENTER to continue...";
                cin.get();
            }
            else
            {
                cout << "Enter Customer Name: ";
                cin >> pname;
                hm.searchCustomer(pname);
            }
            break;
        case 5:
            if (::count == 0) 
            {
                cout << "\nRooms are not available. Please add the rooms first.";
                cout << "\nPress ENTER to continue...";
                cin.get();
            }
            else
            {
                cout << "Enter Room Number : ";
                cin >> rno;
                hm.checkOut(rno);
            }
            break;
        case 6:
            hm.guestSummaryReport();
            break;
        case 7:
            cout << "\nTHANK YOU! FOR USING SOFTWARE ";
            break;
        default:
            cout << "\nPlease Enter correct option";
            cout << "\nPress ENTER to continue...";
            cin.get();
            break;
        }
    } while (opt != 7);
    
    cin.ignore(10000, '\n');
    cout << "\nPress ENTER to exit...";
    cin.get();
    
    return 0;
}
