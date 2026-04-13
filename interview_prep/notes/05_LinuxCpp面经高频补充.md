# Linux C++ 面经高频补充

这份是按网络面经和官方文档查漏补缺整理的。复习时优先看“会被怎么问”和“回答抓手”。

参考资料：
- Linux man-pages: epoll(7): https://man7.org/linux/man-pages/man7/epoll.7.html
- Linux man-pages: mmap(2): https://man7.org/linux/man-pages/man2/munmap.2.html
- cppreference: condition_variable::wait: https://en.cppreference.com/w/cpp/thread/condition_variable/wait
- TechCPP 面试指南: https://github.com/youngyangyang04/TechCPP
- Linux C/C++ 服务器面经整理: https://developer.aliyun.com/article/681127
- 字节 C++ 后端一面面经示例: https://www.nowcoder.com/discuss/681647794771218432

## 1 epoll LT / ET 必问

会被怎么问：
- select、poll、epoll 区别？
- epoll LT 和 ET 区别？
- ET 为什么必须配合非阻塞 fd？
- ET 下为什么要一直读到 `EAGAIN`？

回答抓手：
- LT 是水平触发，只要 fd 仍然可读/可写，下次 `epoll_wait` 还会返回。
- ET 是边缘触发，只在状态变化时通知一次；如果只读一部分，剩余数据可能不会再次触发事件。
- 所以 ET 要配合 `O_NONBLOCK`，并在读写循环里一直处理到 `read/write` 返回 `EAGAIN`。
- Reactor 里常见做法：主循环拿到事件后，读完当前 fd 的可读数据，解析出完整消息，再投递业务处理。

项目落点：
- IM 的 WebSocket 长连接如果用 ET，读事件回调里不能只 `read` 一次，要把 socket 缓冲区读空，再把字节流交给应用层协议解码器处理粘包拆包。

## 2 阻塞 / 非阻塞 / 同步 / 异步

容易混淆：
- 阻塞/非阻塞描述调用者发起 I/O 后，调用是否立刻返回。
- 同步/异步描述 I/O 完成这件事由谁负责，以及调用者是否需要主动等待结果。
- Linux 常见 Reactor + epoll 本质上仍是同步 I/O 多路复用：事件就绪后，应用自己调用 `read/write` 完成数据拷贝。

回答抓手：
- 非阻塞 socket + epoll 的价值不是让读写自动完成，而是让少量线程管理大量 fd，只在就绪时处理。
- 真异步 I/O 更接近内核完成 I/O 后通知应用，例如 Linux AIO/io_uring 这类方向；普通 epoll 面试里不要误说成“异步 I/O 已经帮我读好了”。

## 3 TCP 半关闭、EOF 和异常断开

会被怎么问：
- `read` 返回 0 表示什么？
- TCP 四次挥手为什么可能分成四步？
- `shutdown` 和 `close` 区别？

回答抓手：
- 对端正常关闭写方向后，本端 `read` 会读到 0，表示 EOF。
- `shutdown(fd, SHUT_WR)` 只关闭本端写方向，仍可继续读；`close` 是引用计数意义上的关闭 fd。
- TCP 是全双工，两个方向可以独立关闭，所以挥手通常是 FIN/ACK 各走一遍。

项目落点：
- 长连接服务里读到 0 要清理连接状态和路由缓存；异常错误要区分可重试错误和真实断连。

## 4 进程地址空间和内存映射

会被怎么问：
- 全局变量、static、堆、栈、mmap 分别在哪里？
- 进程虚拟地址空间有什么用？
- `mmap` 和普通 `read/write` 有什么区别？

回答抓手：
- text 存代码，data 存已初始化全局/静态变量，bss 存未初始化全局/静态变量，heap 管动态分配，stack 管函数栈帧，mmap 区域常见于动态库、文件映射、匿名映射。
- 虚拟内存提供进程隔离、权限保护、按需加载、共享库复用和内存映射能力。
- `mmap` 把文件或匿名对象映射进虚拟地址空间，访问方式像读写内存；需要注意页粒度、同步、生命周期和缺页成本。

## 5 文件描述符与常见 socket 选项

会被怎么问：
- fd 是什么？
- `SO_REUSEADDR` 有什么用？
- `TCP_NODELAY`、keepalive、linger 是什么？

回答抓手：
- fd 是进程打开文件表里的索引，socket、pipe、普通文件、eventfd/timerfd 都可以用 fd 表示。
- `SO_REUSEADDR` 常用于服务端快速重启绑定端口，避免 TIME_WAIT 等状态影响 bind。
- `TCP_NODELAY` 关闭 Nagle，降低小包延迟，但可能增加包数量。
- keepalive 用来探测长时间空闲连接是否仍然活着。
- linger 影响 `close` 时是否等待未发送数据，以及是否可能发 RST。

## 6 条件变量和虚假唤醒

会被怎么问：
- condition_variable 为什么要配合 mutex？
- 为什么 `wait` 要写谓词？
- notify 在 unlock 前还是后？

回答抓手：
- 条件变量等待的是“共享状态满足某个条件”，这个状态必须由 mutex 保护。
- `wait(lock, pred)` 等价于在循环里检查条件，可防虚假唤醒，也能处理 notify 早于 wait 的情况。
- notify 放锁内或锁外都能工作；工程里常见做法是先修改状态、释放锁、再 notify，减少被唤醒线程立刻抢锁失败。

## 7 伪共享和缓存友好

会被怎么问：
- 为什么 vector 遍历通常比 list 快？
- 什么是 cache line？
- 多线程里两个变量没有共享同一个值，为什么还会互相拖慢？

回答抓手：
- CPU 缓存按 cache line 传输，常见大小是 64 字节。
- vector 连续内存局部性好；list 节点分散，指针跳转多，缓存命中差。
- 伪共享是多个线程频繁写不同变量，但这些变量落在同一个 cache line 上，导致缓存行反复失效。
- 热路径计数器可以用 padding 或 `alignas(64)` 隔离，但不要过早优化，要先用 perf/压测证明热点。

## 8 性能排查顺序

会被怎么问：
- QPS 上不去怎么排查？
- Linux 服务器负载高怎么定位？

回答抓手：
- 先看系统指标：CPU、内存、磁盘 I/O、网络、连接数、上下文切换。
- 再看应用：日志耗时、锁竞争、线程池队列长度、连接池等待、Redis/MySQL 慢查询、Kafka 堆积。
- 最后看代码热点：`perf top/record/report` 找 CPU 热点，Valgrind/ASan 查内存问题，gdb/core 看崩溃栈。
- 优化优先级：异步化、批量化、池化、缓存化、减少拷贝、减少锁粒度、水平扩容。

