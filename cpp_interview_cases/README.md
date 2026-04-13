# C++ interview runnable cases

These examples are based on the notes in `biji/面试2 cpp八股.md` and a little bit of `biji/面试3 linux+网络.md`.

All cases are intentionally short. Each file focuses on one interview point and can be compiled alone.

## Run one case

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic .\cpp_interview_cases\01_init_static_constexpr.cpp -o .\cpp_interview_cases\01_init_static_constexpr.exe
.\cpp_interview_cases\01_init_static_constexpr.exe
```

## Run all cases

```powershell
powershell -ExecutionPolicy Bypass -File .\cpp_interview_cases\run_all.ps1
```

## Case map

- `01_init_static_constexpr.cpp`: constructor initialization order, `static`, `const`, `constexpr`
- `02_new_malloc_raii.cpp`: `malloc` vs `new`, placement new, RAII
- `03_virtual_destructor.cpp`: virtual dispatch and virtual destructor
- `04_vector_invalidation.cpp`: `vector` capacity and pointer/iterator invalidation
- `05_move_forward.cpp`: copy, move, `std::forward`, perfect forwarding
- `06_smart_pointer_cycle.cpp`: `shared_ptr` cycle and `weak_ptr`
- `07_casts_and_bytes.cpp`: four casts and safer byte parsing
- `08_lambda_capture.cpp`: lambda capture by value/reference and lifetime risk
- `09_mutex_atomic.cpp`: `mutex`, `atomic`, and shared state protection
- `10_length_prefixed_decoder.cpp`: TCP sticky/split packet handling with `length + body`
- `11_sort_strict_weak.cpp`: `std::sort` comparator and strict weak ordering
- `12_blocking_queue.cpp`: producer-consumer model with `condition_variable`
- `13_shared_mutex_route_cache.cpp`: read-heavy local route cache with `shared_mutex`
- `14_lru_cache.cpp`: LRU cache core used in cache-aside thinking
- `15_async_logger.cpp`: async logging by queue + background thread
- `16_scope_timer.cpp`: RAII timer with `steady_clock`
- `17_binary_chunk_file_io.cpp`: chunked binary file I/O
- `18_signal_slot.cpp`: tiny signal-slot / observer pattern demo
- `19_thread_pool.cpp`: simple fixed-size thread pool
- `20_retry_backoff_dlq.cpp`: retry, exponential backoff, and DLQ idea

