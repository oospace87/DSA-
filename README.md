1. Project Overview

The Bus Cabin Management System is a desktop application developed using C++ and the Qt Framework.It is designed to automate
the process of seat reservation, passenger tracking, and waitlist management for transport operators.
The project focuses on utilizing efficient Data Structures and Algorithms (DSA) to manage real-time updates and data persistence.

2. Key Functionalities

•	Seat Allocation: Provides a graphical 5x4 grid representing the bus layout for seat selection.

•	Passenger Manifest: Maintains a dynamic record of all booked passengers.

•	Automated Waitlist: Handles overbooking by placing additional passengers in a queue.

•	Dynamic Reassignment: When a booking is canceled, the system automatically assigns the vacant seat to the next person in the waiting list.

•	Data Search: Allows administrators to search for passengers by name or unique Ticket ID.

•	Persistent Storage: Records are saved to a local text file to ensure data is retained after the application is closed.

3. Technical Implementation

The system relies on three core data structures to ensure performance:

• 2D Matrix: Used to represent the physical seating arrangement (4*5), allowing for instant checks on seat availability.
   
• Singly Linked List: Used to store the passenger manifest. This allows for efficient memory usage as passengers are added or removed dynamically.
	
• FIFO Queue: Implements the "First-In, First-Out" logic for the waiting list, ensuring that the first person to join the list is the first to be reassigned a seat.
   
4. Tech Stack

•	Language: C++

•	UI Framework: Qt 6 (Widgets)

•For Login Purpose:

   -username: admin

   -password: admin123


