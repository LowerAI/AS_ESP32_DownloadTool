# AS_ESP32_DownloadTool

ESP32FlashDownloadTool is a Windows desktop application used for burning firmware to ESP32 series chips. This tool targets the firmware burning scripts released with AScript, providing a graphical interface to conveniently allow users to select the firmware folder, chip type, and COM port, and implements the firmware burning function through esptool. Therefore  <span style="color: red;">⚠❗️❗️❗️ Do not use this tool on other ESP32 chips that are not AScript firmware to avoid losses! ! !</span>

## Special Note
1. The cause is that the official burning script only supports successful burning after installing the esptool library in a standard Python environment, but my local system environment does not use the standard Python environment, so I have to manually modify the official script every time to burn. Then, when I download a new firmware to replace the old one on the disk, I often forget to keep the previously modified script and end up deleting it together, which means I have to modify the script again. So this GUI was written to completely get rid of the Python environment and use it directly esptool.exe Execute commands to achieve the same functionality.

2 esptool.exe from github esptool release page , has been integrated into the exe of this project's Relaese, so delete the one in the same directory esptool.exe Also, do not panic. Restarting the main program will automatically release the built-in esptool.exe Go to the same directory.

3. Because my board is esp32-s3, so only this model was tested. The other three models' boards, please friends who need them to test and help provide feedback. We will do our best to optimize and improve them within our capabilities.

<p align="center">
  <img src="./烧录界面.png" width="600">
</p>

## Features

- **Graphical Interface**: Simple and intuitive MFC dialog-based UI
- **Serial Port Management**: Automatically detects and lists available COM ports
- **Firmware Selection**: Supports browsing and selecting the firmware folder
- **Chip Selection**: Supports multiple ESP32 chip variants
- **Real-time Logging**: Displays detailed logs during the flashing process, with color-coded log types (Info, Success, Error, Warning)
- **Multithreaded Flashing**: Executes flashing operations in a separate thread to prevent UI freezing
- **Embedded Resources**: Embeds esptool.exe directly into the application resources

## System Requirements

- Windows 7 or later
- Visual Studio 2017 or later (development environment)
- MFC library

## Installation Instructions

1. Download the pre-compiled application, or open the solution file `AS_ESP32_DownloadTool.sln` in Visual Studio
2. Build the project to generate the executable file
3. Run the compiled `Esp32FlashDownloadTool.exe`

## Usage Guide

1. **Select Firmware Folder**: Click the "Select Firmware" button to browse and choose the folder containing the firmware files
2. **Select Chip Type**: Choose the target ESP32 chip model from the dropdown menu
3. **Select COM Port**: Select the COM port to which the ESP32 device is connected from the dropdown menu
4. **Start Flashing**: Click the "Flash" button to begin the firmware flashing process
5. **View Logs**: Monitor the flashing progress and results in the log area

## Project Structure

```
AS_ESP32_DownloadTool/
├── Esp32FlashDownloadTool/
│   ├── Esp32FlashDownloadTool.cpp     # Application entry point
│   ├── Esp32FlashDownloadTool.h       # Application header file
│   ├── Esp32FlashDownloadToolDlg.cpp  # Main dialog implementation
│   ├── Esp32FlashDownloadToolDlg.h    # Main dialog header file
│   ├── Esp32FlashDownloadTool.rc      # Resource file
│   ├── resource.h                     # Resource ID definitions
│   └── res/                           # Resource folder
├── AS_ESP32_DownloadTool.sln          # Visual Studio solution file
└── LICENSE.txt                        # License file
```

## Technology Stack

- **Programming Language**: C++
- **Framework**: MFC (Microsoft Foundation Classes)
- **Flashing Tool**: esptool

## License

This project is licensed under the terms specified in the `LICENSE.txt` file.

## Notes

- Ensure the ESP32 device is properly connected to your computer’s USB port
- Do not disconnect the device or close the application during the flashing process
- Some ESP32 devices may require holding the Boot button to enter download mode