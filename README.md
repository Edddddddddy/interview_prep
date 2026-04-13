# interview_prep

Linux C++ / C++ / Qt interview preparation notes and runnable examples.

## Start here

- Structured review entry: [interview_prep/README.md](interview_prep/README.md)
- Original notes: [biji](biji)
- Standard C++ runnable cases: [cpp_interview_cases](cpp_interview_cases)
- Linux-only runnable cases: [linux_interview_cases](linux_interview_cases)
- Qt + CMake example: [qt_interview_cases](qt_interview_cases)
- GitHub PR workflow: [interview_prep/notes/06_GitHub_PR流程.md](interview_prep/notes/06_GitHub_PR流程.md)

## Quick run

Windows standard C++ cases:

```powershell
powershell -ExecutionPolicy Bypass -File .\cpp_interview_cases\run_all.ps1
```

Linux standard C++ cases:

```bash
cd cpp_interview_cases
bash run_all.sh
```

Linux-specific cases:

```bash
cd linux_interview_cases
make
make run
```

Qt example:

Open `qt_interview_cases/signal_slot_timer/CMakeLists.txt` with Qt Creator, or follow the command-line instructions in [qt_interview_cases/README.md](qt_interview_cases/README.md).
