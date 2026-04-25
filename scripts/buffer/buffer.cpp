/**
 * @title: buffer.cpp
 * @author: Ale
 * @date: 2026/04/25
 * @brief: realization of buffer class
 */


#include "buffer.h"

/**
 * @brief CLASS CONSTRUCTOR
 */

Buffer::Buffer(int initBuffsize) : buffer_(initBuffsize), readIndex_(0), writeIndex_(0) {}

    
/**
 * @brief CAPACITY INQUIRY
 */


size_t Buffer::WriteableBytes() const {
    return buffer_.size() - writeIndex_;
}


size_t Buffer::ReadableBytes() const {
    return writeIndex_ - readIndex_;
}


size_t Buffer::PrependableBytes() const {
    return readIndex_;
}


/**
 * @brief READ RELATED
 */


const char* Buffer::Peek() const {
    return BeginPtr_() + readIndex_;
}   


void Buffer::Retrieve(size_t len) {

}      


void Buffer::RetrieveUntil(const char* end) {

}


void Buffer::RetrieveAll() {

}     


std::string Buffer::RetrieveAllToStr() {

}        

/**
 * @brief WRITE RELATED
 */


void Buffer::EnsureWriteable(size_t len) const {

}


void Buffer::HasWritten(size_t len) const {
    
}  


const char* Buffer::BeginWriteConst() const {
    
} 


char* Buffer::BeginWrite() {
    
}                    


void Buffer::Append(const std::string& str) {
    
}  


void Buffer::Append(const char* str, size_t len) {
    
}   


void Buffer::Append(const void* data, size_t len) {
    
}  


void Buffer::Append(const Buffer* buff) {
    
}            

/**
 * @brief I/O OPERATIONS
 */


ssize_t Buffer::ReadFd(int fd, int* Errno) {

}


ssize_t Buffer::WriteFd(int fd, int* Errno) {

} 


/**
 * @brief MEMBER VARIABLE
 */


char* Buffer::BeginPtr() {
    return &*buffer_.begin();
}   


const char* Buffer::BeginPtr_() const {
    return &*buffer_.begin();
}


void Buffer::MakeSpace_(size_t len) {

}


