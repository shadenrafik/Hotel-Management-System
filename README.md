# Hotel Management System

A robust, C-based console application designed to streamline hotel operations, including room reservations, cancellations, guest management, and billing. This project demonstrates modular programming in C, utilizing file-based persistence and strictly adhering to functional requirements.

## Technical Stack
* **Language:** C (ISO C Standard)
* **Architecture:** Modular design with separate Header (`.h`) and Source (`.c`) files.
* ]**Persistence:** Text-based database system (`users.txt`, `Room.txt`, `Reservation.txt`).
* **Interface:** Console-based UI with colorful output (Bonus Feature).

## Key Features

### 1. Access Control
* **Secure Login:** Authentication system requiring valid username and password credentials stored in `users.txt`.
* **Role Management:** Restricts system access to authorized hotel staff only.

### 2. Reservation Management
* **Room Booking:** Captures customer details (Name, National ID, Email, Mobile) and assigns rooms based on category (SeaView, LakeView, GardenView).
* **Auto-ID Generation:** Generates a unique, random Reservation ID for every new booking.
* **Modification:** Allows staff to edit reservation details (e.g., dates, room category) for existing records.
* **Cancellation:** Logic to cancel unconfirmed reservations and immediately release the room back to the "Available" pool.

### 3. Operations & Workflow
* **Check-In:** Validates reservation details and updates status from "Unconfirmed" to "Confirmed".
* **Check-Out & Billing:** Automatically calculates the total bill based on the number of nights and room price, then archives the reservation.
* **Availability Tracking:** Real-time updates to `Room.txt` to reflect "Reserved" or "Available" statuses.

### 4. Search & Reporting
* **Advanced Query:** Search for reservations by Customer Name, Room Number, or Room Status.
* **Daily Reports:** Generates a list of all customers checked in on a specific date.
* **Sorting:** Displays reservation data sorted by date (Bonus Feature).

## Data Structure
The system relies on three core files for data persistence:
1.  **`users.txt`**: Stores staff login credentials.
2.  **`Room.txt`**: Tracks room numbers, categories, prices, and current status.
3.  **`Reservation.txt`**: Stores comprehensive booking details including Customer IDs and Check-in dates.

## Contributors
* Abdelrahman Ahmed
* Sara Hany
* Hayat Tarek
* Shaden Rafik
* Zeina Emad
