CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -pthread

TARGETS := 01_mmap_shared_counter 02_pipe_process 03_epoll_timerfd 04_sendfile_copy 05_epoll_et_drain 06_socketpair_half_close 07_process_memory_layout 08_false_sharing

.PHONY: all clean run

all: $(TARGETS)

%: %.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

run: all
	./01_mmap_shared_counter
	./02_pipe_process
	./03_epoll_timerfd
	./04_sendfile_copy
	./05_epoll_et_drain
	./06_socketpair_half_close
	./07_process_memory_layout
	./08_false_sharing

clean:
	rm -f $(TARGETS) sendfile_src.txt sendfile_dst.txt
