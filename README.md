# Hospital Management System (HMS)

A modular, high-performance command-line **Hospital Management System** written in C++17. Designed to run beautifully in the terminal with rich colors, secure validation, and persistent file-based storage.

---

## Key Features

- 🏥 **Patient Dashboard**: Register patients, view patient tables, search by ID or name, and securely edit records.
- 🩺 **Doctor Registry**: Onboard medical staff, set consultation fees, search specialties, and toggle availability.
- 📅 **Appointment Desk**: Book consultations with safety-checks on Patient and Doctor IDs, see joined name schedules, and manage cancellations.
- 💳 **Billing & Financials**: Calculate totals automatically, issue detailed ASCII invoices, log payments, and view revenue summaries.
- 💾 **CSV File DB**: Flat-file persistence automatically saves and loads data from/to the `data/` folder on exit and startup.
- 🎨 **Modern Console UI**: ANSI styling codes for styled headers, clean boundaries, and colored success/warning alerts.

---

## File Structure

```text
d:\hospital management system\
│
├── .gitignore
├── README.md
│
├── .vscode/
│   ├── tasks.json         # VS Code C++ Build task (g++)
│   ├── launch.json        # GDB debug target
│   └── settings.json      # File associations and tab settings
│
├── data/
│   └── .gitkeep           # Tracks the data folder in git
│
└── src/
    ├── main.cpp           # Application entry-point and sub-dashboards
    ├── Hospital.h/.cpp    # Database operations and persistence
    ├── Patient.h/.cpp     # Patient record structures
    ├── Doctor.h/.cpp      # Doctor details and rosters
    ├── Appointment.h/.cpp # Appointments bookings
    ├── Billing.h/.cpp     # Financial invoicing structures
    └── ConsoleUtils.h     # High-quality validation and terminal formatting helpers
```

---

## 🛠️ Step 1: Install C++ Compiler (MinGW-w64)

To compile C++ programs on Windows, you need a C++ compiler like `g++` (MinGW-w64). Follow these quick steps:

1. **Download MSYS2**:
   - Go to [msys2.org](https://www.msys2.org) and download the installer.
   - Run the installer and complete the setup.
2. **Install C++ Toolchain**:
   - Once MSYS2 opens, type this command and press Enter:
     ```bash
     pacman -S --needed base-devel mingw-w64-ucrt-x86_64-toolchain
     ```
   - Press Enter to select all packages, and confirm `Y` to install.
3. **Add Compiler to System Environment Path**:
   - In Windows Search, type **"Edit the system environment variables"** and press Enter.
   - Click the **"Environment Variables..."** button at the bottom.
   - Under **System variables**, select `Path` and click **"Edit..."**.
   - Click **"New"** and add: `C:\msys64\mingw64\bin` (or `C:\msys64\ucrt64\bin` based on what MSYS2 installed).
   - Click **OK** on all windows.
   - Close and restart VS Code so it refreshes its system path!

---

## 💻 Step 2: Open and Run in VS Code

1. Open VS Code.
2. Select **File > Open Folder...** and open `D:\hospital management system`.
3. If you don't have it already, search extensions for **C/C++** (by Microsoft) and install it.
4. **Compile & Build**:
   - Click the **Terminal** tab on the top menu of VS Code, and click **Run Build Task...** (or press `Ctrl+Shift+B`).
   - Choose **Build Hospital System**. This compiles all `.cpp` files into a single `main.exe` in seconds!
5. **Run & Debug**:
   - Open any code file (e.g. `src/main.cpp`).
   - Press `F5` to start debugging. VS Code will build the project automatically and launch GDB so you can use breakpoints.
   - Alternatively, you can open the integrated terminal in VS Code and type:
     ```powershell
     .\main.exe
     ```

---

## 🚀 Step 3: Push Your Project to GitHub

To store this code on your personal GitHub account, open the VS Code terminal (or standard Git Bash/PowerShell) in this folder and follow these commands:

### 1. Initialize Local Git Repository
```powershell
# 1. Initialize the git repo
git init

# 2. Add all source files to staging
git add .

# 3. Create your first commit
git commit -m "Initial commit: Hospital Management System in C++"
```

### 2. Connect to Your GitHub Account
1. Open your browser and go to [github.com](https://github.com).
2. Sign in, and click the **"New"** repository button in the top-left or top-right.
3. Give it a name like `hospital-management-cpp`, set it to **Public** or **Private**, and click **"Create repository"**.
   - *Note: Do not check "Add a README", "Add .gitignore", or "Choose a license" because we already created them.*
4. Copy the two commands shown in the **"…or push an existing repository from the command line"** section. They will look similar to this:
```powershell
# Link your local folder to GitHub (replace with your actual URL)
git remote add origin https://github.com/YOUR_USERNAME/hospital-management-cpp.git

# Set your main branch name
git branch -M main

# Push the code to GitHub!
git push -u origin main
```

Your code will now be securely uploaded and beautifully organized on GitHub!
