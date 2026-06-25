# Windows Workspace Organizer (Windows OS)

This project consists of two tools designed to automate and organize your desktop windows layout using the native Windows API.

## How It Works

### 1. Find Window Coordinates (`SearchForCoordinates` folder) This tool helps you retrieve the exact positioning and size of any active window.
* Open the C++ file and replace `"Steam"` with the exact title of the window you want to track (e.g., `L"Google Chrome"`). 
* Note: This tool is **case-sensitive**, so make sure to type the exact window title as it appears in the Title Bar.
* Run the code to get the window's coordinates (X, Y, Width, and Height).

### 2. Organize Your Workspace (`WindowOrganizer` folder) Once you have the coordinates, you can use this tool to position all your favorite windows automatically with a single shortcut.
* Open the `main.cpp` file and add your windows inside the layout configuration vector in `main()` using the numbers you collected.

**Example:**
If `SearchForCoordinates` gives you these details for Chrome:
**X (left):** 1920
**Y (top):** -778
**Width:** 1080
**Height:** 936

You simply add it to your configuration array like this:
```cpp
{L"Chrome", 1920, -778, 1080, 936},
```

## Important Notes
**Partial Name Matching: Unlike the search tool, the WindowOrganizer uses partial name matching, You don't need to type the full title typing just "Chrome" or "Google" will successfully detect the window.**

**Customizing the Hotkey: The default hotkey to trigger the organization is "ALT + F11." You can change this in the code but you'll need to check the "<windows.h>" documentation for the specific Virtual-Key codes (VK codes) you want to use.**

**Background Execution: Once compiled into an .exe file, the script is designed to run silently in the background without a console window, To close it you will need to terminate its process via the Windows Task Manager or restart your PC.**


---

# Compilation & Running Requirements

### Prerequisites

To compile and run this project, you need a environment that supports the **"Windows API (Win32)"** This code is platform-dependent and will only run on "Windows OS".

### 1. Supported Operating System

* Windows 10 or Windows 11 (Both 32-bit and 64-bit architectures).

### 2. Required Compiler & IDE

**You need a C++ compiler capable of linking Windows system libraries. Recommended options:**

* Microsoft Visual Studio** (2019 / 2022) with the "Desktop development with C++" workload installed (*Highly Recommended*).
* MinGW-w64 / GCC** (via CLion, VS Code, or command line) — ensure you link the required Windows libraries if configuring manually.

### 3. Dependencies & Libraries

The code relies exclusively on native Windows API headers and standard C++ libraries No external third-party installations are required:

* `<windows.h>` (Provides core Win32 APIs like `EnumWindows`, `MoveWindow`, and `RegisterHotKey`).
* `<iostream>`, `<vector>`, `<string>` (Standard C++ Library headers).

### 4. Build Configurations

* **Character Set:** Must be configured to **Use Unicode Character Set** (since the code utilizes `wstring`, `GetWindowTextW`, and `FindWindowW`).
* **Linker Directives:** The code uses `#pragma comment(linker, "/SUBSYSTEM:windows /ENTRY:mainCRTStartup")` to hide the console window. This works out-of-the-box in MSVC (Visual Studio). If using GCC/MinGW, you may need to add the `-mwindows` compiler flag instead.
