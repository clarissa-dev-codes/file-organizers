# Linux Auto Folder Organizer (C++)

A lightweight, event-driven background utility written in C++17 that automatically monitors your Linux `Downloads` directory and sorts incoming files into categorized subfolders in real time.

## Overview

Instead of relying on resource-heavy polling loops or third-party dependencies, this tool hooks directly into the Linux kernel's `inotify` subsystem. It remains idle with near-zero CPU usage until a file finishes writing or is moved into the target directory, at which point it immediately organizes the file based on its extension.

## Features

- **Zero-Dependency Native Execution:** Built solely with the C++17 Standard Library (`<filesystem>`) and POSIX/Linux kernel headers (`<sys/inotify.h>`).
- **Event-Driven Monitoring:** Listens specifically for `IN_CLOSE_WRITE` and `IN_MOVED_TO` events so files are only moved after download or transfer operations complete.
- **Download Safety Guards:** Automatically ignores hidden files (`.`) and active browser temporary extensions (`.crdownload`, `.part`, `.tmp`).
- **Collision Prevention:** Appends an epoch timestamp to filenames if a file with the same name already exists in the destination folder, preventing accidental data overwrites.
- **Automated Categorization:** Sorts files into `Images`, `Documents`, `Archives`, `Installers`, `Media`, `Code`, and `Other`.

## Prerequisites

- Linux operating system (Ubuntu, Debian, Fedora, Arch, etc.)
- C++17 compatible compiler (`g++` 8.0 or later)

## Installation and Usage

1. **Clone the repository:**
   ```bash
   git clone https://github.com
   cd linux-folder-organizer
   ```

2. **Compile the source code:**
   ```bash
   g++ -std=c++17 -O2 -Wall main.cpp -o organizer
   ```

3. **Run the organizer:**
   ```bash
   ./organizer
   ```
   The application will begin monitoring `~/Downloads`. Press `Ctrl+C` in the terminal to stop the process.

## File Categories

| Category | Supported Extensions |
| :--- | :--- |
| **Images** | `.jpg`, `.jpeg`, `.png`, `.gif`, `.webp`, `.svg` |
| **Documents** | `.pdf`, `.docx`, `.txt`, `.xlsx`, `.csv`, `.md` |
| **Archives** | `.zip`, `.tar`, `.gz`, `.rar`, `.7z` |
| **Installers** | `.deb`, `.appimage`, `.sh`, `.iso` |
| **Media** | `.mp4`, `.mkv`, `.mp3`, `.wav` |
| **Code** | `.cpp`, `.h`, `.py`, `.js`, `.ts` |
| **Other** | All remaining file extensions |

## License

This project is open source and available under the MIT License.
