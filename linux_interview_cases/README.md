# Linux interview cases

These examples require Linux APIs and are intended to run on a Linux host.

```bash
make
make run
make clean
```

Case map:

- `01_mmap_shared_counter.cpp`: `fork` + anonymous shared `mmap`
- `02_pipe_process.cpp`: parent-child process communication with `pipe`
- `03_epoll_timerfd.cpp`: `epoll` waiting on `timerfd`
- `04_sendfile_copy.cpp`: file copy with `sendfile`
- `05_epoll_et_drain.cpp`: edge-triggered epoll must drain until `EAGAIN`
- `06_socketpair_half_close.cpp`: stream half-close and EOF
- `07_process_memory_layout.cpp`: rough process memory layout addresses
- `08_false_sharing.cpp`: false sharing vs cache-line padding
