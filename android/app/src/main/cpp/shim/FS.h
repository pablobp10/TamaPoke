#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string>
class File {
public:
    operator bool() const { return false; }
    size_t write(const uint8_t*, size_t) { return 0; }
    size_t read(uint8_t*, size_t) { return 0; }
    int read() { return -1; }
    size_t size() const { return 0; }
    void close() {}
    const char* name() const { return ""; }
};
class FS {
public:
    bool exists(const char*) { return false; }
    File open(const char*, const char* = "r") { return File(); }
    bool mkdir(const char*) { return false; }
    bool remove(const char*) { return false; }
};
