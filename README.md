# Hotel Room Allotment System (C++ Console Application)

## 🚀 Overview
This project is a sophisticated, console-based **Hotel Room Allotment System** developed in **C++** using **Object-Oriented Programming (OOP)** principles. It is designed for efficient resource management, moving beyond simple CRUD operations to incorporate **scheduling logic**, **conflict resolution**, and **priority-based room assignment**.

The system enables real-time management of room inventory, check-in/check-out processes, booking modifications, and reporting on resource utilization metrics.

---

## ✨ Key Features & Functionality
This system provides a full suite of modular methods essential for modern hotel management, ensuring optimal resource utilization and efficiency.

| Feature Area | Description | Implementation Details |
| :--- | :--- | :--- |
| **Allotment Efficiency** | Manages room assignments, ensuring maximum occupancy while preventing scheduling overlaps. | Uses date-to-integer conversion logic for precise conflict detection (`isConflict` function). |
| **Scheduling Logic** | Implements robust logic to handle complex booking scenarios, including **conflicts, cancellations, and upgrades**. | Check-In logic includes conflict checks. Dedicated functions handle modifications and cancellations, logging the changes via `modification_status`. |
| **Priority Assignment** | Supports **priority-based room assignment** to manage demand from VIP clients or essential reservations. | The `Customer` class stores an integer `priority_level` which is assessed during the check-in process. |
| **Real-Time Availability** | Provides immediate checks on room status and suggests potential upgrade options. | The `getAvailRoom` function uses `std::sort` to display higher-value rooms first, acting as an upgrade suggestion mechanism. |
| **Modular Methods** | Includes dedicated functions for booking modifications (upgrades/priority changes) and detailed utilization reports. | The `modifyBooking` function handles changes to rent and priority, ensuring data integrity. |

---

## 🏛️ Object-Oriented Implementation (OOP)
The architecture is built on three main classes to ensure **modularity** and **abstraction**:

### 1. `Customer`
* **Purpose:** Encapsulates all personal and booking-specific data for a guest, including dates and payment information.
* **Key Data:** `name`, `from_date`, `to_date`, `priority_level`.

### 2. `Room`
* **Purpose:** Encapsulates the core physical and current reservation state of a room.
* **Abstraction:** Provides public methods (`addRoom`, `searchRoom`, `displayRoom`) that expose required functionality while hiding the internal array management.
* **Key Data:** `roomNumber`, `rent`, `status`, `modification_status`.

### 3. `HotelMgnt`
* **Purpose:** The central logic controller. This class handles all transactions and reports.
* **Inheritance:** It uses **Protected Inheritance** from the `Room` class to gain access to room data and methods, demonstrating the *is-a-type-of* relationship (Management is built upon Rooms).
* **Polymorphism (Concept):** While not explicitly using function overloading/overriding, the modular separation of duties (e.g., `checkIn` vs. `checkOut`) achieves a form of method polymorphism by handling different functional aspects of a booking lifecycle.

---

## ⚙️ Data Structures & Scheduling
The system uses efficient mechanisms, typical of array-based data structures, optimized with scheduling utilities:

* **Fixed-Size Array (`Room rooms[max]`):** Used as the primary inventory data structure for fast indexing and lookups.
* **Date Scheduling Logic:** The utility function `dateToInteger()` and the core boolean function `isConflict()` perform the scheduling analysis. This logic determines if a new booking interval overlaps with an existing reservation in the same room.
* **Optimal Resource Utilization:** The `guestSummaryReport()` calculates and displays the **Utilization Rate**, providing a metric to assess the optimal use of hotel resources. The `getAvailRoom()` function uses `std::sort` to implement a prioritization strategy.

---

## 🛠️ Build and Run Instructions
This is a standard C++ application intended to run in a Unix-like console environment (e.g., macOS, Linux, or MinGW on Windows).

### Prerequisites
A C++ Compiler (e.g., `g++` or `clang`)

### Compilation
1.  Save the source code as `hotel_allotment_system.cpp`.
2.  Compile the program using the following command:
    ```bash
    g++ hotel_allotment_system.cpp -o hotel_system
    ```

### Execution
Run the compiled executable from your terminal:
```bash
./hotel_system
```
Note: The application uses the system("clear") command for refreshing the console screen and cin.ignore()/cin.get() for pausing, which provides a clean user experience in the command line.

---
## 🗺️ System Menu Walkthrough
Upon execution, the main menu provides access to all core operations:

1.  **Manage Rooms (Inventory/Modifications):** Add rooms, search inventory, or access the booking modification sub-menu.
2.  **Check-In Room (Conflict & Priority Assignment):** Initiates a booking, requests priority level, and checks for date conflicts.
3.  **Available Rooms (Real-Time Check & Upgrade Suggestion):** Displays currently available rooms, sorted by rent (upgrade recommendation).
4.  **Search Customer:** Looks up a guest's reservation by name.
5.  **Check-Out Room (Cancellation Logic):** Finalizes a stay, calculates the bill, and updates room status.
6.  **Guest Summary Report (Utilization Metrics):** Generates resource usage statistics.
7.  **Exit:** Terminate the application.