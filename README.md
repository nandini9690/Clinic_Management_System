# Clinic_Management_System

A C-based clinic management system with a backend server (`clinic_server.exe`) and a web frontend (`index.html`), organized across modules for patient registration, queue handling, priority scheduling, service workflows, search, and history tracking.

## Project Structure

- `main.c` — Entry point and server setup
- `patient.h` — Shared data structures and headers
- `registration.c` — Patient registration logic
- `queue.c` — Standard queue management
- `priority.c` — Priority-based patient handling
- `service.c` — Clinic service operations
- `search.c` — Patient lookup and search
- `history.c` — Patient and service history tracking
- `index.html` — Frontend interface
- `clinic_server.exe` — Compiled Windows executable

## Prerequisites

- **Windows** environment (uses Winsock via `-lws2_32`)
- **GCC / MinGW** (`gcc`) available in your terminal (`PATH`)
- A web browser to open `index.html`

## Build and Run

1. Open your terminal (Command Prompt or PowerShell) in the project directory containing the source files.
2. Compile the server executable with Winsock linking:

   ```bash
   gcc main.c registration.c queue.c priority.c service.c search.c history.c -lws2_32 -o clinic_server.exe
   .\clinic_server.exe
   
