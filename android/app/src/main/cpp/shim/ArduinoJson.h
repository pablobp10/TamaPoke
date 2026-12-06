#pragma once
// Minimal ArduinoJson stub for Android port.
#include <string>
#include <stdint.h>
class JsonVariantConst {
public:
    template<typename T> T as() const { return T(); }
    const char* as() const { return ""; }
    bool isNull() const { return true; }
    JsonVariantConst operator[](const char*) const { return JsonVariantConst(); }
    JsonVariantConst operator[](int) const { return JsonVariantConst(); }
    size_t size() const { return 0; }
    template<typename T> operator T() const { return T(); }
};
class JsonVariant : public JsonVariantConst {
public:
    JsonVariant operator[](const char*) { return JsonVariant(); }
    JsonVariant operator[](int) { return JsonVariant(); }
    template<typename T> JsonVariant& operator=(T) { return *this; }
    template<typename T> void add(T) {}
    bool isNull() const { return true; }
};
class JsonArray {
public:
    int size() const { return 0; }
    JsonVariantConst operator[](int) const { return JsonVariantConst(); }
    JsonVariant operator[](int) { return JsonVariant(); }
    template<typename T> void add(T) {}
    class iterator { public: JsonVariant operator*(){return JsonVariant();} iterator& operator++(){return *this;} bool operator!=(const iterator&)const{return false;} };
    iterator begin(){return iterator();} iterator end(){return iterator();} 
};
class JsonArrayConst : public JsonArray { public: };
class JsonObject {
public:
    bool isNull() const { return true; }
    JsonVariantConst operator[](const char*) const { return JsonVariantConst(); }
};
class JsonDocument {
public:
    JsonVariant operator[](const char*) { return JsonVariant(); }
    JsonVariantConst operator[](const char*) const { return JsonVariantConst(); }
    template<typename T> T as() const { return T(); }
    bool isNull() const { return true; }
};
inline void deserializeJson(JsonDocument&, const char*) {}
inline void deserializeJson(JsonDocument&, const std::string&) {}
inline void serializeJson(const JsonDocument&, std::string&) {}
