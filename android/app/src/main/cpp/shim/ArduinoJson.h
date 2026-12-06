#pragma once
// Minimal ArduinoJson v7-ish stub for Android port compilation.
#include <string>
#include <stdint.h>
#include <stddef.h>

class JsonVariantConst;
class JsonVariant;
class JsonArray;
class JsonArrayConst;
class JsonObject;

class JsonVariantConst {
public:
    template<typename T> T as() const { return T(); }
    const char* as() const { return nullptr; }
    bool isNull() const { return true; }
    template<typename T> bool is() const { return false; }
    size_t size() const { return 0; }
    JsonVariantConst operator[](const char*) const { return JsonVariantConst(); }
    JsonVariantConst operator[](int) const { return JsonVariantConst(); }
    template<typename T> T operator|(T def) const { return def; }
    const char* operator|(const char* def) const { return def; }
    operator bool() const { return false; }
    operator int() const { return 0; }
    operator long() const { return 0; }
    operator unsigned long() const { return 0; }
    operator unsigned int() const { return 0; }
    operator double() const { return 0.0; }
    operator const char*() const { return nullptr; }
    struct It { JsonVariantConst operator*() const { return JsonVariantConst(); } It& operator++(){return *this;} bool operator!=(const It&) const { return false; } };
    It begin() const { return It(); } It end() const { return It(); }
};

class JsonObject {
public:
    bool isNull() const { return false; }
    JsonVariant operator[](const char*);
    JsonVariantConst operator[](const char*) const { return JsonVariantConst(); }
    template<typename T> T add() { return T(); }
    template<typename T> void set(const char*, T) {}
    struct It { struct P { const char* k; JsonVariantConst v; const char* key() const {return k;} JsonVariantConst value() const {return v;} }; P operator*() const { return P{"", JsonVariantConst()}; } It& operator++(){return *this;} bool operator!=(const It&) const { return false; } };
    It begin() const { return It(); } It end() const { return It(); }
};

class JsonArray {
public:
    int size() const { return 0; }
    JsonVariant operator[](int);
    JsonVariantConst operator[](int) const { return JsonVariantConst(); }
    template<typename T> T add() { return T(); }
    template<typename T> void add(T) {}
    struct It { JsonVariant operator*() const; It& operator++(){return *this;} bool operator!=(const It&) const { return false; } };
    It begin() const; It end() const;
};
class JsonArrayConst : public JsonVariantConst {
public:
    struct It { JsonVariantConst operator*() const { return JsonVariantConst(); } It& operator++(){return *this;} bool operator!=(const It&) const { return false; } };
    It begin() const { return It(); } It end() const { return It(); }
    JsonVariantConst operator[](int) const { return JsonVariantConst(); }
    size_t size() const { return 0; }
};

class JsonVariant : public JsonVariantConst {
public:
    JsonVariant operator[](const char*) { return JsonVariant(); }
    JsonVariant operator[](int) { return JsonVariant(); }
    template<typename T> JsonVariant& operator=(T) { return *this; }
    JsonVariant& operator=(const char*) { return *this; }
    template<typename T> T add() { return T(); }
    template<typename T> void add(T) {}
    template<typename T> T as() const { return T(); }
    template<typename T> bool is() const { return false; }
    operator JsonObject() const { return JsonObject(); }
    operator JsonArray() const { return JsonArray(); }
    using JsonVariantConst::operator[];
};

class JsonDocument {
public:
    JsonVariant operator[](const char*) { return JsonVariant(); }
    JsonVariantConst operator[](const char*) const { return JsonVariantConst(); }
    template<typename T> T as() const { return T(); }
    template<typename T> bool is() const { return false; }
    bool isNull() const { return true; }
    void clear() {}
    size_t size() const { return 0; }
};

inline JsonVariant JsonObject::operator[](const char*) { return JsonVariant(); }
inline JsonVariant JsonArray::operator[](int) { return JsonVariant(); }
inline JsonVariant JsonArray::It::operator*() const { return JsonVariant(); }
inline JsonArray::It JsonArray::begin() const { return It(); }
inline JsonArray::It JsonArray::end() const { return It(); }

template<typename T> inline T deserializeJson(JsonDocument&, const char*) { return T(); }
template<typename T> inline T deserializeJson(JsonDocument&, const char*, size_t) { return T(); }
template<typename T> inline T deserializeJson(JsonDocument&, const std::string&) { return T(); }
template<typename T, typename U> inline size_t serializeJson(const T&, U&) { return 0; }
template<typename T> inline size_t serializeJson(const T&, char*, size_t) { return 0; }

class DeserializationError {
public:
    operator bool() const { return true; }
    const char* c_str() const { return "stub"; }
};
