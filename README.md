# Hotel Management System

[cite_start]A robust, C-based console application designed to streamline hotel operations, including room reservations, cancellations, guest management, and billing[cite: 740]. This project demonstrates modular programming in C, utilizing file-based persistence and strictly adhering to functional requirements.

## Technical Stack
* **Language:** C (ISO C Standard)
* [cite_start]**Architecture:** Modular design with separate Header (`.h`) and Source (`.c`) files[cite: 829].
* [cite_start]**Persistence:** Text-based database system (`users.txt`, `Room.txt`, `Reservation.txt`)[cite: 835].
* [cite_start]**Interface:** Console-based UI with colorful output (Bonus Feature)[cite: 825].

## Key Features

### 1. Access Control
* [cite_start]**Secure Login:** Authentication system requiring valid username and password credentials stored in `users.txt`[cite: 745, 747].
* [cite_start]**Role Management:** Restricts system access to authorized hotel staff only[cite: 746].

### 2. Reservation Management
* [cite_start]**Room Booking:** Captures customer details (Name, National ID, Email, Mobile) and assigns rooms based on category (SeaView, LakeView, GardenView)[cite: 763, 771].
* [cite_start]**Auto-ID Generation:** Generates a unique, random Reservation ID for every new booking[cite: 772].
* [cite_start]**Modification:** Allows staff to edit reservation details (e.g., dates, room category) for existing records[cite: 788].
* [cite_start]**Cancellation:** Logic to cancel unconfirmed reservations and immediately release the room back to the "Available" pool[cite: 781, 782].

### 3. Operations & Workflow
* [cite_start]**Check-In:** Validates reservation details and updates status from "Unconfirmed" to "Confirmed"[cite: 777].
* [cite_start]**Check-Out & Billing:** Automatically calculates the total bill based on the number of nights and room price, then archives the reservation[cite: 805, 806].
* [cite_start]**Availability Tracking:** Real-time updates to `Room.txt` to reflect "Reserved" or "Available" statuses[cite: 790, 810].

### 4. Search & Reporting
* [cite_start]**Advanced Query:** Search for reservations by Customer Name, Room Number, or Room Status[cite: 812].
* [cite_start]**Daily Reports:** Generates a list of all customers checked in on a specific date[cite: 819].
* [cite_start]**Sorting:** Displays reservation data sorted by date (Bonus Feature)[cite: 827].

## Data Structure
The system relies on three core files for data persistence:
1.  [cite_start]**`users.txt`**: Stores staff login credentials[cite: 836].
2.  [cite_start]**`Room.txt`**: Tracks room numbers, categories, prices, and current status[cite: 837].
3.  [cite_start]**`Reservation.txt`**: Stores comprehensive booking details including Customer IDs and Check-in dates[cite: 840].

## Contributors
* Mohamed Bahig
* Sara Hany
* Hayat Tarek
* Shaden Rafik
