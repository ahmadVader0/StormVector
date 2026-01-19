# StormVector - Nmap Command Builder

A sophisticated interactive terminal-based application for building, managing, and exporting optimized Nmap scanning commands. Built with C++ using self-balancing data structures (AVL trees and BSTs) for efficient flag and template management.

## 🎯 Features

### Core Functionality
- **Interactive Command Builder** - Build Nmap commands step-by-step with guided flag selection
- **Flag Database** - 72+ Nmap flags organized by category with conflict detection
- **Template System** - Save and reuse complex command templates with usage tracking
- **Command History** - Track and reload previously executed commands
- **Export Options** - Export commands as text files or executable bash scripts

### Advanced Features
- **AVL Tree Implementation** - Balanced binary search tree for O(log n) flag lookups and auto-balancing
- **Binary Search Tree (BST)** - Efficient template management with prefix and token-based searching
- **Usage Tracking** - Automatically sorts flags by frequency of use on shutdown
- **Conflict Detection** - Warns when incompatible flags are combined
- **Input Validation** - Comprehensive bounds checking and input sanitization
- **Persistent Storage** - Auto-saves templates, history, and flag usage statistics

### Data Structures Showcase
This project demonstrates real-world applications of:
- **AVL Trees** - Self-balancing trees maintain O(log n) performance for frequent lookups and insertions
- **Binary Search Trees** - Enable efficient prefix and token-based template searches
- **Dynamic Usage Tracking** - Shows why self-balancing trees are essential for performance-critical applications

## 📋 System Requirements

### Windows
- **MinGW64** - GCC compiler (tested with g++ -std=c++11)
- **PowerShell 5.1+** - For running commands
- **Terminal with UTF-8 Support** - For proper Unicode rendering

### Linux/macOS
- **GCC/G++ 4.8+** - With C++11 support
- **Make** (optional) - For build automation
- **POSIX-compliant shell** - bash, zsh, etc.

## 🚀 Installation & Setup

### Windows Setup

#### 1. Clone or Download Project
```bash
git clone https://github.com/yourusername/StormVector.git
cd StormVector
```

#### 2. Install MinGW64 (if not already installed)
```bash
# Download from: https://www.msys2.org/
# Install MSYS2, then run in MSYS2 terminal:
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-gdb
```

#### 3. Build the Project
```bash
# Navigate to project directory
cd w:\Ahmad Kamal\S3\StormVector

# Run the build task (using VS Code)
# Or compile manually:
C:\msys64\mingw64\bin\g++.exe -fdiagnostics-color=always -std=c++11 -Wall -Wextra -g ^
  -I.\includes .\src\*.cpp -o .\build\nmap_builder.exe
```

### Linux/macOS Setup

```bash
# Install compiler
# Ubuntu/Debian:
sudo apt-get install build-essential

# macOS:
brew install gcc

# Clone and build
git clone https://github.com/yourusername/StormVector.git
cd StormVector
g++ -std=c++11 -Wall -Wextra -I./includes ./src/*.cpp -o ./build/nmap_builder

# Run
./build/nmap_builder
```

## 🎮 Running the Application

### Windows (Critical for Unicode Support)
```powershell
# Open PowerShell and navigate to project directory
cd w:\Ahmad Kamal\S3\StormVector

# IMPORTANT: Enable UTF-8 encoding for proper Unicode character rendering
chcp 65001

# Run the application
.\build\nmap_builder.exe
```

**Why `chcp 65001` is needed:**
- The application uses Unicode box-drawing characters (█ ╗ ╚ ║ etc.)
- The StormVector ASCII art banner requires UTF-8 encoding
- Without this, characters will display incorrectly
- The setting persists only for the current PowerShell session

### Linux/macOS
```bash
cd StormVector
./build/nmap_builder
```

## 📖 Usage Guide

### Main Menu
```
╔════════════════════════════════════════╗
║         STORM VECTOR Main Menu          ║
╠════════════════════════════════════════╣
║ [1] Build Command                      ║
║ [2] Manage Templates                   ║
║ [3] Browse Flags                       ║
║ [4] View Trees                         ║
║ [5] Command History                    ║
║ [6] Export Final Command               ║
║ [7] Exit                               ║
╚════════════════════════════════════════╝
```

### Building Commands

1. **Select Option [1] - Build Command**
   - Set target IP/hostname
   - Add flags using guided selection or manual entry
   - System warns about conflicting flags
   - Preview command before finalizing

2. **Add Flags** - Two methods:
   - **Guided**: Browse categories and select from compatible flags
   - **Manual**: Type flag directly (e.g., `-sS`, `-T4`)

3. **Manage Templates**
   - Save current command as reusable template
   - Load saved templates
   - Search by prefix or flag tokens
   - View most-used templates

### Example Workflow
```
1. Select [1] Build Command
2. Enter target: 192.168.1.0/24
3. Add flag: -sS (guided selection)
4. Add flag: -T4
5. Add flag: -A
6. Preview: nmap -sS -T4 -A 192.168.1.0/24
7. Select [6] Export
8. Export as bash script
9. Exit (flags auto-saved by usage frequency)
```

## 📁 Project Structure

```
StormVector/
├── README.md                  # This file
├── includes/                  # Header files
│   ├── App.h                 # Main application controller
│   ├── AVL.h                 # AVL tree for flags
│   ├── BST.h                 # BST for templates
│   ├── CommandBuilder.h      # Command construction
│   ├── Exporter.h            # Export functionality
│   ├── FlagsLoader.h         # CSV flag loader
│   ├── Menu.h                # Menu system
│   ├── TemplatesIO.h         # Template I/O
│   ├── UI.h                  # Terminal UI
│   └── Utils.h               # Utility functions
├── src/                       # Implementation files
│   ├── App.cpp               # Application logic
│   ├── AVL.cpp               # AVL tree implementation
│   ├── BST.cpp               # BST implementation
│   ├── CommandBuilder.cpp    # Command building logic
│   ├── Exporter.cpp          # Export implementations
│   ├── FlagsLoader.cpp       # Flag CSV parsing
│   ├── main.cpp              # Entry point
│   ├── Menu.cpp              # Menu implementations
│   ├── TemplatesIO.cpp       # Template file I/O
│   ├── UI.cpp                # UI rendering
│   └── Utils.cpp             # Utility implementations
├── data/                      # Data files
│   ├── flags.csv             # Nmap flags database
│   ├── templates.txt         # Saved templates
│   └── history.txt           # Command history
├── output/                    # Export destination
│   └── *.sh                  # Exported bash scripts
└── build/                     # Compiled binaries
    └── nmap_builder.exe      # Main executable
```

## 🏗️ Architecture

### Data Structures

#### AVL Tree (Flag Database)
```cpp
struct FlagNode {
    std::string flag;           // e.g., "-sS"
    std::string category;       // e.g., "Port_Scanning"
    std::string description;    // Description
    std::string conflicts[5];   // Conflicting flags
    int conflictCount;          // Number of conflicts
    int usageCount;             // Usage frequency
    FlagNode* left;
    FlagNode* right;
    int height;                 // For balancing
};
```

**Why AVL Tree?**
- O(log n) insertion, deletion, and search
- Self-balancing prevents degradation to O(n)
- Efficient in-order traversal for sorted flag display
- Perfect for tracking usage frequency

#### Binary Search Tree (Template Database)
```cpp
struct TemplateNode {
    std::string name;           // Template name
    std::string description;    // Description
    std::string command;        // Nmap command
    int usageCount;             // Usage tracking
    TemplateNode* left;
    TemplateNode* right;
};
```

**Why BST?**
- Efficient prefix-based template searches
- Token search for finding templates containing specific flags
- In-order traversal for alphabetical listing
- Maintains sorted order naturally

### Key Classes

| Class | Purpose | Key Features |
|-------|---------|--------------|
| `AVLTree` | Flag management | Self-balancing, O(log n) operations, conflict tracking |
| `BST` | Template management | Prefix search, token search, usage tracking |
| `CommandBuilder` | Command assembly | State management, conflict detection, history |
| `FlagsLoader` | Data loading | CSV parsing, bounds checking, validation |
| `Menu` | User interface | Input handling, navigation, display |
| `Exporter` | Output generation | Bash scripts, text files, history logging |

## 🔒 Safety & Robustness

### Input Validation
- **Array bounds checking** - All array accesses validated
- **String length limits** - Prevents buffer overflow
  - Template names: max 100 chars
  - Descriptions: max 500 chars
  - Commands: max 1000 chars
- **Null pointer checks** - All pointers validated
- **Input sanitization** - Special characters removed

### Error Handling
- **File operation validation** - Checks before reading/writing
- **Graceful degradation** - Continues with warnings, not crashes
- **User feedback** - Clear error and warning messages
- **Invalid selection handling** - Shows feedback instead of silent failure

## 🎨 Terminal Requirements

### Supported Terminals

| OS | Terminal | Encoding | Unicode Support |
|----|----------|----------|-----------------|
| Windows | PowerShell 5.1+ | UTF-8 (chcp 65001) | ✅ Requires chcp |
| Windows | Windows Terminal | UTF-8 | ✅ Default |
| Linux | bash/zsh | UTF-8 | ✅ Default |
| macOS | Terminal/iTerm2 | UTF-8 | ✅ Default |

### Unicode Characters Used
- Box drawing: `┌ ┐ └ ┘ ├ ┤ │ ─ ┼`
- Symbols: `✓ ✗ ⚠ ℹ ◆ • █ ╗ ╚ ║`

## 📊 Data Persistence

### Automatic Saving
- **Templates** - Saved on application shutdown
- **History** - Persisted in `data/history.txt`
- **Flags** - Reordered by usage frequency on exit
- **Usage Stats** - Flag usage counts maintained

### Data Files
```
data/
├── flags.csv          # 72+ Nmap flags (auto-sorted by usage)
├── templates.txt      # User-created command templates
└── history.txt        # Recent commands executed
```

## 🧪 Testing & Validation

### Build Verification
```bash
# Windows
g++ -std=c++11 -Wall -Wextra -I.\includes .\src\*.cpp -o .\build\nmap_builder.exe

# Linux/macOS
g++ -std=c++11 -Wall -Wextra -I./includes ./src/*.cpp -o ./build/nmap_builder
```

### Runtime Testing
1. Start application - verify initialization
2. Browse flags - test AVL tree traversal
3. Add conflicting flags - verify conflict detection
4. Save template - test BST insertion
5. Load template - test parsing and flag extraction
6. Export command - verify file creation
7. Exit - verify data persistence and flag resorting

## 📝 Example Commands

### Web Server Scanning
```
Target: 192.168.1.100
Flags: -sV -T4 -p 80,443,8080,8443
Result: nmap -sV -T4 -p 80,443,8080,8443 192.168.1.100
```

### Stealth Network Scan
```
Target: 10.0.0.0/24
Flags: -sS -T2 -Pn
Result: nmap -sS -T2 -Pn 10.0.0.0/24
```

### Full Service Enumeration
```
Target: example.com
Flags: -sV -p- -T4 -A
Result: nmap -sV -p- -T4 -A example.com
```

## 🤝 Contributing

### Code Standards
- C++11 compatible
- Consistent naming (camelCase for functions/variables, PascalCase for classes)
- Comprehensive error checking
- Input validation for all user-supplied data

### Adding New Flags
1. Edit `data/flags.csv`
2. Format: `flag,category,description,conflicts`
3. Example: `-sU,Port_Scanning,UDP scan,-`

### Adding New Templates
1. Use the application's "Save as Template" feature, or
2. Edit `data/templates.txt`
3. Format: `name|description|command`

## 🐛 Troubleshooting

### Unicode Characters Display Incorrectly (Windows)
```powershell
# Solution: Run chcp 65001 before starting application
chcp 65001
.\build\nmap_builder.exe
```

### Application Won't Start
- Ensure all files in `data/` directory exist
- Check that `includes/` and `src/` directories are present
- Verify compilation completed without errors

### Flags Not Loading
- Check `data/flags.csv` format: `flag,category,description,conflicts`
- Ensure no blank lines at file start
- Verify UTF-8 encoding with no BOM

### Templates Disappear
- Check file permissions on `data/templates.txt`
- Ensure `data/` directory is writable
- Verify application shut down properly (press [7] Exit)

## 📈 Performance

### Time Complexity
| Operation | AVL Tree | BST |
|-----------|----------|-----|
| Search | O(log n) | O(log n) avg |
| Insert | O(log n) | O(log n) avg |
| Delete | O(log n) | O(log n) avg |
| Range Query | O(log n + k) | O(log n + k) |

### Space Complexity
- AVL Tree: O(n) for n flags
- BST: O(n) for n templates
- Total: ~O(n) for n flags + m templates

### Typical Performance
- Load 72 flags: ~5ms
- Load 33 templates: ~2ms
- Flag lookup: <1ms
- Template search: <1ms

## 📄 License

[Add your license here - e.g., MIT, GPL, etc.]

## 👨‍💻 Author

**Ahmad Kamal**
- Project: StormVector - Nmap Command Builder
- Year: 2026
- Purpose: Educational demonstration of data structures (AVL Trees, BSTs)

## 🙏 Acknowledgments

- Nmap project for comprehensive network scanning capabilities
- Educational resource for data structures implementation
- Terminal UI design inspiration from popular CLI tools

## 📞 Support

For issues, questions, or contributions:
1. Check the [Troubleshooting](#-troubleshooting) section
2. Review the [Usage Guide](#-usage-guide)
3. Open an issue on GitHub with:
   - OS and terminal information
   - Steps to reproduce
   - Expected vs actual behavior

---

**Happy Network Scanning! 🚀**

*Remember: Always obtain proper authorization before scanning networks.*
