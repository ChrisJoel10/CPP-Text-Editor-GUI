# Qt Text Editor

A text editor built with C++ and Qt 6. Designed to be a fast and simple Notepad clone with essential editing features.

![Main Interface](docs/GUI.png)

## Features

*   **File Operations**: Create New, Open, Save, and Save As support.
*   **Standard Editing**: Undo, Redo, Cut, Copy, and Paste functionality.
*   **Search**: Find text within the document with case-sensitivity options.
*   **Formatting**: Customizable font settings and toggleable Word Wrap.
*   **Status Bar**: Real-time line and column indicators.
*   **Cross-Platform**: Runs on Windows, Linux, and macOS (Qt 6).

## Screenshots

| Font Settings | Edit Menu |
|:---:|:---:|
| ![Font Settings](docs/font_settings.png) | ![Edit Options](docs/options%201.png) |

| View Options | Help & About |
|:---:|:---:|
| ![View Options](docs/options%202.png) | ![Help Menu](docs/options%203.png) |

## Build Instructions

### Prerequisites
*   **C++ Compiler** (MinGW, MSVC, GCC, or Clang)
*   **Qt 6** (Widgets module)
*   **CMake** (3.16 or higher)

### Building from Source

1.  **Clone the repository**:
    ```bash
    git clone https://github.com/yourusername/qt-text-editor.git
    cd qt-text-editor
    ```

2.  **Create a build directory**:
    ```bash
    mkdir build
    cd build
    ```

3.  **Configure with CMake**:
    *   *Windows (MinGW)*:
        ```cmd
        cmake -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="C:\Qt\6.10.1\mingw_64" ..
        ```
    *   *Linux/macOS*:
        ```bash
        cmake ..
        ```

4.  **Build**:
    ```bash
    cmake --build .
    ```

5.  **Run**:
    *   On Windows, you may need to run `windeployqt` or add Qt bin to PATH.
    ```cmd
    .\QtTextEditor.exe
    ```

## License

This project is open source and available under the [MIT License](LICENSE).
