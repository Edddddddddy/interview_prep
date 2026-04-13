# Qt interview cases

Open `signal_slot_timer/CMakeLists.txt` with Qt Creator, or build from command line after CMake is available.

This case demonstrates:

- Qt Widgets application structure
- signal-slot connection
- object lifetime through normal C++ ownership
- `QTimer` event-loop callback
- CMake build with Qt5 or Qt6

Windows command line example for the local Qt 5.15.2 MinGW kit:

```powershell
cmake -S .\signal_slot_timer -B .\signal_slot_timer\build -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH=C:\Users\lcy\software\QT\5.15.2\mingw81_64\lib\cmake -DCMAKE_CXX_COMPILER=C:\Users\lcy\software\QT\Tools\mingw810_64\bin\g++.exe -DCMAKE_MAKE_PROGRAM=C:\Users\lcy\software\QT\Tools\mingw810_64\bin\mingw32-make.exe
cmake --build .\signal_slot_timer\build
```

The app accepts `--auto-quit` for automated smoke tests.
