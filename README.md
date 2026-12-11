# Waste Collection and Municipal Complaint Management System

A menu-driven C programming mini-project for registering public waste complaints, assigning collection vehicles, updating complaint status, searching complaints, and generating area-wise reports.

## Files
- `main.c` - Main program and project modules
- `settings.c` - Defines the shared municipal name used with `extern`
- `complaints.dat` - Created automatically when complaint records are saved

## Features
1. Register a complaint with a street address or GPS coordinates.
2. Assign a collection vehicle to a complaint.
3. Update complaint status.
4. Display all complaints.
5. Generate an area-wise report.
6. Search for a complaint by ID.
7. View sample waste collection schedules.
8. Save and load complaint records using file handling.

## C concepts demonstrated
- Arrays
- User-defined functions
- Pointers
- Structures
- Union
- File handling (`fopen`, `fread`, `fwrite`, `fclose`)
- Storage classes: `auto`, `register`, `static`, and `extern`

## Compile using GCC

Run this command in the project folder:

```bash
gcc main.c settings.c -o waste
```

Run on Linux/macOS:

```bash
./waste
```

On Windows:

```bash
waste.exe
```

## Notes
- This is an educational console prototype.
- Vehicle details and collection schedules are sample data.
- GPS coordinates are entered manually; live GPS tracking is not implemented.
- Complaint data is stored in `complaints.dat` in the same folder as the program.
- This project is a starting point. Team members should understand, test, and customize their own modules before submission.
