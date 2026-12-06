#pragma once
#include <stdint.h>
#include <string>
#include <map>

// Minimal ESP32 Preferences shim backed by a single file per namespace.
// Persisted under the directory set by tamapoke_prefs_set_dir().
void tamapoke_prefs_set_dir(const char *dir);

class Preferences {
public:
    bool begin(const char *name, bool readOnly = false);
    void end();
    void clear();
    bool remove(const char *key);
    bool isKey(const char *key);

    size_t putUChar(const char *key, uint8_t value);
    size_t putChar(const char *key, int8_t value);
    size_t putShort(const char *key, int16_t value);
    size_t putUShort(const char *key, uint16_t value);
    size_t putInt(const char *key, int32_t value);
    size_t putUInt(const char *key, uint32_t value);
    size_t putLong(const char *key, int32_t value);
    size_t putULong(const char *key, uint32_t value);
    size_t putULong64(const char *key, uint64_t value);
    size_t putBool(const char *key, bool value);
    size_t putString(const char *key, const char *value);
    size_t putString(const char *key, const std::string &value);
    size_t putBytes(const char *key, const void *value, size_t len);

    uint8_t  getUChar(const char *key, uint8_t def = 0);
    int8_t   getChar(const char *key, int8_t def = 0);
    int16_t  getShort(const char *key, int16_t def = 0);
    uint16_t getUShort(const char *key, uint16_t def = 0);
    int32_t  getInt(const char *key, int32_t def = 0);
    uint32_t getUInt(const char *key, uint32_t def = 0);
    int32_t  getLong(const char *key, int32_t def = 0);
    uint32_t getULong(const char *key, uint32_t def = 0);
    uint64_t getULong64(const char *key, uint64_t def = 0);
    bool     getBool(const char *key, bool def = false);
    size_t   getString(const char *key, char *buf, size_t maxLen);
    std::string getString(const char *key, const std::string &def = "");
    size_t   getBytesLength(const char *key);
    size_t   getBytes(const char *key, void *buf, size_t maxLen);

private:
    std::string ns;
    bool ro = false;
    bool dirty = false;
    std::map<std::string, std::string> kv; // value stored as raw bytes in std::string
    std::string path() const;
    void load();
    void save();
    std::map<std::string, std::string>::iterator find(const char *key);
};
