# 字节客户端一面复习入口

这套目录把原始笔记、简历补充点和可运行案例重新组织成面试复习路径。

## 建议顺序

1. 先读 [notes/00_复习地图.md](notes/00_复习地图.md)，明确一面高频主线。
2. 再读 [notes/01_Cpp核心查漏补缺.md](notes/01_Cpp核心查漏补缺.md)，把 C++ 对象模型、内存、并发、STL 讲顺。
3. 根据简历项目读 [notes/02_项目追问地图.md](notes/02_项目追问地图.md)，重点准备 IM、文件存储、云原生平台、Qt 实时可视化。
4. 需要跑代码时看 [notes/03_案例运行说明.md](notes/03_案例运行说明.md)。
5. 面前最后 30 分钟看 [notes/04_一面速查清单.md](notes/04_一面速查清单.md)。
6. Linux C++ 高频面经补充看 [notes/05_LinuxCpp面经高频补充.md](notes/05_LinuxCpp面经高频补充.md)。
7. 如果要练习团队协作流程，看 [notes/06_GitHub_PR流程.md](notes/06_GitHub_PR流程.md)。

## 目录说明

- 原始笔记：`../biji`
- 标准 C++ 案例：`../cpp_interview_cases`
- Linux 专属案例：`../linux_interview_cases`
- Qt + CMake 案例：`../qt_interview_cases`

## 查漏补缺结论

你原来 C++、MySQL、TCP 网络主干已经比较完整。简历里还需要加强的高频追问主要是：

- gRPC 双向流为什么比逐条 unary 更适合 IM 热路径。
- Kafka partition、consumer group、offset、幂等、DLQ 怎么讲。
- Redis 路由、缓存一致性、限流、分布式锁的边界。
- Linux 虚拟内存、IPC、mmap、sendfile、epoll 的可运行理解。
- 线程池、连接池、异步日志、定时器这些基础组件的工程取舍。
- Qt 信号槽、对象树、线程亲和性、CMake 构建、OpenGL 渲染管线。
- gtest、Valgrind、perf、JMeter 怎么从“会用工具”讲到“怎么定位问题”。
