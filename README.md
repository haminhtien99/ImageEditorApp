# ImageEditorApp

A simple image editor built with **C++** and **Qt5**.  
Features include:
- Open and save images (`.png`, `.jpg`, `.jpeg`, `.bmp`)
- Zoom and scroll images in the main window
- Crop images with a selection rectangle
- Make white backgrounds transparent (signature/background removal)
- Undo and Redo (up to 2 steps)
- Toolbar and menus with custom icons

---

## 📦 Requirements

- CMake (>= 3.10)
- C++17 compiler
- Qt5 (Core, Gui, Widgets modules)

On Ubuntu/Debian you can install Qt5 with:

```bash
sudo apt-get install qtbase5-dev qt5-qmake
```
## ⚙️ Build Instructions
Clone the repository and build
```bash
git clone https://github.com/haminhtien99/ImageEditorApp.git
cd ImageEditorApp
mkdir build
cmake -S . -B build
cmake --build build
```
Run the app
```bash
./build/ImageEditorApp
```
## 📂 Project Structure

```ruby
ImageEditorApp/
├── include/              # Header files
│   ├── MainWindow.h
│   ├── ImageEditor.h
│   ├── ImageView.h
│   ├── CropDialog.h
│   ├── ReplaceDialog.h
│   ├── TransparentDialog.h
│   └── CropSelectionWidget.h
├── src/                  # Source files
│   ├── main.cpp
│   ├── MainWindow.cpp
│   ├── ImageEditor.cpp
│   ├── ImageView.cpp
│   ├── CropDialog.cpp
│   ├── ReplaceDialog.cpp
│   ├── TransparentDialog.cpp
│   └── CropSelectionWidget.cpp
├── resources/            # Icons and Qt resources
│   ├── icons/
│   │   ├── app.png
│   │   ├── open.png
│   │   ├── save.png
│   │   ├── crop.png
│   │   ├── transparent.png
│   │   ├── undo.png
│   │   └── redo.png
│   └── resources.qrc
├── CMakeLists.txt
└── README.md

```

## 🖼️ Usage

- **File → Open**: Select an image to edit.

- **Edit → Crop**: Draw a rectangle to crop. Opens a Crop dialog.

- **Edit → Get Transparent**: Open transparent view (separates white background).

- **Undo/Redo**: Available after crop/transparent actions.

- **File → Save**: Saves as .png (recommended) or .jpg.

## 🛠️ Notes

- Icons are embedded in the executable using Qt resource system (resources.qrc).

- App icon (app.png) will show in the taskbar and window title bar.