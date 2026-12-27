# ✈️ SkyDesk – Airline Ticket Booking System

SkyDesk is a simple graphical airline ticket booking system developed in C++ using the Raylib graphics library. It allows passengers to select flights, choose seats, book tickets and cancel reservations through an interactive graphical interface.

This project was developed as a first-semester Programming Fundamentals lab project.

## 📚 Project Information

- **University:** Institute of Space Technology (IST), Islamabad
- **Department:** Computer Science
- **Course:** Programming Fundamentals Lab
- **Semester:** 1st Semester
- **Instructor:** Ma'am Shakira Musa Baig
- **Language:** C++
- **Graphics Library:** Raylib
- **Total Lines of Code:** 279

## 👥 Group Members

| Name | Roll Number | Responsibility |
|------|-------------|----------------|
| Muhammad Rumaan | 260201080 | Flights, buttons and main loop |
| Hajra Asif | 260201014 | Seat selection and Auto Seat |
| Aroosh Aamir | 260201055 | Passenger details and file handling |
| Soumya Iqbal | 260201018 | Ticket display and cancellation |

## 🚀 Features

- Graphical User Interface (GUI)
- Multiple flight options
- Interactive seat selection
- Automatic seat selection
- Passenger name input
- Ticket confirmation
- Boarding pass generation
- Ticket cancellation
- Permanent booking storage
- Automatic loading of previous bookings
- Prevention of duplicate seat bookings

## 🛫 Available Flights

All flights depart from Islamabad.

| Flight Code | Destination | Departure | Fare (PKR) |
|-------------|-------------|-----------|------------|
| SD101 | Karachi | 08:30 | 18,000 |
| SD202 | Lahore | 10:15 | 12,500 |
| SD303 | Skardu | 12:40 | 22,000 |
| SD104 | Karachi | 17:00 | 19,500 |

## 💺 Seat Management

Each flight contains 36 seats arranged in 6 rows and 6 columns.

| Color | Meaning |
|-------|---------|
| 🔵 Blue | Available seat |
| 🟢 Green | Selected seat |
| 🟡 Gold | Booked seat |

### Auto Seat

The Auto Seat feature automatically searches for the first available seat using a simple for loop.

It starts searching from seat 1A and continues until it finds an empty seat. If all seats are occupied, it displays a flight-full message.

## 🧠 Programming Concepts Used

- Variables and constants
- Data types
- One-dimensional arrays
- Two-dimensional arrays
- Functions
- Conditional statements (if-else)
- For loops
- While loops
- Boolean expressions
- Strings
- File handling
- Mouse and keyboard input
- Graphical programming

## 📂 Project Files

| File | Description |
|------|-------------|
| SkyDesk_Simple.cpp | Complete source code |
| skydesk_simple.txt | Automatically generated booking records |
| SkyDesk_Simple_Lab_Report.docx | Project lab report |
| SkyDesk_Simple_Line_by_Line.pdf | Detailed code explanation |

## ⚙️ Installation and Execution

### Windows (MSYS2 UCRT64)

Install the C++ compiler and Raylib using the UCRT64 terminal.

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-raylib
```

Open the terminal in the folder containing the source code.

Compile the program.

```bash
g++ -std=c++17 SkyDesk_Simple.cpp -o SkyDesk.exe -lraylib -lopengl32 -lgdi32 -lwinmm
```

Run the program.

```bash
./SkyDesk.exe
```

### Ubuntu / Linux

Make sure G++ and Raylib are installed.

Compile the program.

```bash
g++ -std=c++17 SkyDesk_Simple.cpp -o SkyDesk -lraylib
```

Run the program.

```bash
./SkyDesk
```

## 🎮 How to Use

1. Launch the SkyDesk application.
2. Select a flight by clicking the Open button.
3. Enter the passenger's name.
4. Select an available seat or click Auto Seat.
5. Click Confirm booking.
6. View the generated boarding pass.
7. Return to the seat selection screen if required.
8. Click a booked seat to view its ticket.
9. Click Cancel ticket and confirm to release the seat.

## 💾 File Handling

SkyDesk uses a text file named `skydesk_simple.txt` to store booking records.

The file is automatically created when the first booking is successfully saved.

Example of stored data.

```text
0 0 Ali Khan
1 5 Ahmed
2 7 Noor
2 7 -
```

Each record contains three values.

- The first value represents the flight index.
- The second value represents the seat index.
- The third value represents the passenger's name.
- A dash (-) represents a cancelled booking.

The program automatically loads previous booking records whenever it starts.

## 🔧 Main Functions

| Function | Purpose |
|----------|---------|
| main() | Controls the complete program |
| clicked() | Detects mouse clicks |
| button() | Creates interactive buttons |
| openFlight() | Opens the selected flight |
| flights() | Displays available flights |
| seatName() | Converts seat indexes into seat labels |
| autoSeat() | Finds the first available seat |
| drawSeat() | Draws an individual seat |
| seats() | Displays the complete seat map |
| load() | Loads previous booking records |
| save() | Saves booking information |
| readName() | Takes passenger name input |
| confirmBooking() | Validates and confirms bookings |
| booking() | Displays the booking form |
| drawTicket() | Draws the boarding pass |
| cancelTicket() | Cancels a reservation |
| ticket() | Controls the ticket screen |

## 🧩 Code Distribution

| Section | Member | Lines |
|---------|--------|-------|
| Part 1 | Muhammad Rumaan | 5–96 |
| Part 2 | Hajra Asif | 97–155 |
| Part 3A | Aroosh Aamir | 156–228 |
| Part 3B | Soumya Iqbal | 229–279 |

## 🎯 Project Objectives

- Understand the practical implementation of C++ fundamentals.
- Learn how to create graphical interfaces using Raylib.
- Implement seat management using arrays.
- Understand file handling and permanent data storage.
- Improve logical thinking and problem-solving skills.
- Develop teamwork and collaborative programming skills.

## 🔮 Future Improvements

- Passenger login system
- Online payment integration
- Multiple passenger booking
- Flight searching and filtering
- Printable boarding passes
- Database integration
- Admin management panel

## 📌 Limitations

SkyDesk is an educational desktop application that uses sample flight information and local text-file storage. It supports one passenger per booking and does not process real payments or airline reservations.

## 📝 Conclusion

SkyDesk demonstrates how basic C++ programming concepts can be combined to develop a functional graphical application. The project provides practical experience with arrays, functions, loops, conditional statements, file handling and graphical programming.

---

**Developed by Muhammad Rumaan, Hajra Asif, Aroosh Aamir and Soumya Iqbal**

**Institute of Space Technology, Islamabad | BS Computer Science | 2026**
