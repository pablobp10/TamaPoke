#pragma once
// Minimal ArduinoJson stub for Android port.
#include <string>
#include <stdint.h>
class JsonDocument {
public:
    template<typename T> T operator[](const char*) const { return T(); }
    template<typename T> void operator[](const char*) {}
};
class JsonArray { public: int size() const { return 0; } };
class JsonObject { public: bool isNull() const { return true; } };
inline void deserializeJson(JsonDocument&, const char*) {}
inline void deserializeJson(JsonDocument&, const std::string&) {}
inline void serializeJson(const JsonDocument&, std::string&) {}
