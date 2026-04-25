/**
 * @title: buffer.h
 * @author: Ale
 * @date: 2026/04/25
 * @brief: head file of buffer class
 */

#ifndef BUFFER_H
#define BUFFER_H

#include <cstring>
#include <iostream>
#include <unistd.h>
#include <sys/uio.h>
#include <vector>
#include <atomic>
#include <assert.h>

class Buffer {
public:

/**
 * @brief CLASS CONSTRUCTOR
 */
    Buffer(int initBuffsize = 1024);
    ~Buffer() = default;
    
/**
 * @brief CAPACITY INQUIRY
 */
    size_t WriteableBytes() const;      // return the size of writable region
    size_t ReadableBytes() const;       // return the size of readable region
    size_t PrependableBytes() const;    // return the size of prependable region

/**
 * @brief READ RELATED
 */
    const char* Peek() const;               // return the pointer of buffer_[readerIndex_]
    void Retrieve(size_t len);              // read data of size len.
    void RetrieveUntil(const char* end);    // read data until the pointer end.
    void RetrieveAll();                     // read all the readable data.
    std::string RetrieveAllToStr();         // read all the readable data in the format of string.

/**
 * @brief WRITE RELATED
 */
    void EnsureWriteable(size_t len) const; // check that there is len bytes to write
    void HasWritten(size_t len) const;      // write and then move the writeIndex_
    const char* BeginWriteConst() const;    // return the pointer of buffer_[writeIndex_]
    char* BeginWrite();                     // return the pointer of buffer_[writeIndex_]

    void Append(const std::string& str);        // write a string into buffer.
    void Append(const char* str, size_t len);   // write a string of len bytes into buffer.
    void Append(const void* data, size_t len);  // write a object of len bytes into buffer. 
    void Append(const Buffer* buff);            // write data from another buffer into it.

/**
 * @brief I/O OPERATIONS
 */
    ssize_t ReadFd(int fd, int* Errno);     // read data from fd into buffer, usually for socket
    ssize_t WriteFd(int fd, int* Errno);    // write data from buffer into fd, usually for socket

private:

/**
 * @brief PRIVATE AID
 */
    char* BeginPtr();               // return the pointer of the begin
    const char* BeginPtr_() const;  // return the pointer of the begin
    void MakeSpace_(size_t len); 

/**
 * @brief MEMBER VARIABLE
 */
    std::vector<char> buffer_;
    std::atomic<std::size_t> readIndex_;
    std::atomic<std::size_t> writeIndex_;
};

#endif