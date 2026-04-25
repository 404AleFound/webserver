---
title: Buffer 类
author: Ale
data: 2026/04/25
---

# 1 Buffer 类的要求
Buffer 类是一个中间队列：一边往里面生产，另一边往外消费。从 socket 收来的数据先写进 Buffer ，应用层再从 Buffer 取出来读；应用层要发送的数据先写进 Buffer ， 再发到 socket 。每一个链接双向各一个 Buffer ，客户端和服务端均有。


# 2 Buffer 类的数据结构

`Buffer` 类内部使用 `std::vector<char>` 作为连续内存存储。它有两个 `size_t` 类型的成员变量 `readerIndex_` 和 `writerIndex_` ，分别标记可读区域和可写区域的起始位置（以索引方式实现），而不是使用 `char*` 指针来跟踪位置。由于该 `Buffer` 类的底层是通过 `std::vector<char>` 进行维护，当出现自增时，由于 `std::vector<int> ` 重新分配了内存，原来指向它元素的指针会失效，也就是为什么不使用 `char*` 指针来跟踪位置。

![alt text](./assets/buffer_data_struct.png)

从上图中可以看到，两个 `index` 将 vector 的内容分为三块：prependable、readable、writable，各块大小计算方法如下：
- `size of prependable = readIndex`，代表已经被应用层读走的数据区域，可以被复用。
- `size of readable = writeIndex - readIndex`，代表内核已经拷贝进来，单应用层还没来得及读的数据。
- `size of writable = size() - writeIndex`，代表空闲区域，可以继续往里面写入。
并且，始终满足约束条件：
- `0 <= readIndex <= writeIndex <= size()`

# 3 Buffer 类的操作

## 3.1 初始化：Initialization

首先，通过两个常数 `kCheapPrepend` 和 `kInitialSize` ，定义 `prependable` 的初始大小和 `writable` 的初始大小， `readable` 的大小始终为 0，初始化后如下图所示：

![alt text](./assets/buffer-Init.png)

## 3.1 读写循环：read-write cycle

读写操作1：向 Buffer 中写入 200 字节。内核从 socket 接收 200 字节数据，写入 Buffer 的 writable 区域，writeIndex_ 向后移动 200 字节。
![alt text](./assets/wrCycle-1.png)

读写操作2：从 Buffer 中读取 50 字节。应用层从 Buffer 的 readable 区域读取 50 字节数据进行处理，readerIndex_ 向后移动 50 字节，这 50 字节区域变为 prependable 。
![alt text](./assets/wrCycle-2.png)

读写操作3：向 Buffer 中写入 200 字节。内核再次从 socket 接收 200 字节数据，写入 Buffer 的 writable 区域，writeIndex_ 继续向后移动 200 字节。
![alt text](./assets/wrCycle-3.png)

读写操作4：从 Buffer 中读取 350 字节。应用层从 Buffer 的 readable 区域读取 350 字节数据，readerIndex_ 向后移动 350 字节，此时 readable 区域被耗尽，readerIndex_ 与 writeIndex_ 重合， readIndex 和 writeIndex 返回原位以备新一轮使用。
![alt text](./assets/wrCycle-4.png)


## 3.2 自增：auto-increasement

Buffer 类不是固定长度的，其可以基于 std::vector 的自动扩容机制实现自增。

假设当前状态如下，可写入的字节数只有 624：

客户代码一次性写入 1000 字节，而当前可写的字节数只有 624，那么 buffer 会自动增长以容纳全部数据，

## 3.3 大小与容量：size() && capacity()

## 3.4 内部腾挪：internal maneuvering

有时候，经过若干次读写， `readIndex` 移动到了比较靠后的位置，留下了巨大的 `prependable` 空间。

此时，如果我们想要写入 300 字节，而 writeable 只有 200 字节，在这种情况下， Buffer 不会重新分配内存，而是把已有的数据移动到前面去，腾出 writable 空间。

这么做的原因是，如果重新分配内存，反正也是要把数据拷到新分配的内存区域，会造成内存空间的浪费。

## 3.5 可复用：prependable

提供 prependable 空间，可以让程序能以很低的代价在数据前面添加几个字节。

# 4 其他设计方案

##
[Muduo 设计与实现之一：Buffer 类的设计](https://www.cnblogs.com/Solstice/archive/2011/04/17/2018801.html)
