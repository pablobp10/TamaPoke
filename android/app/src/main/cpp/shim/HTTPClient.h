#pragma once
#include <string>
class HTTPClient {
public:
    bool begin(const char*) { return false; }
    int GET() { return -1; }
    std::string getString() { return ""; }
    void end() {}
    void addHeader(const char*, const char*) {}
};
