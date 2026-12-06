#include "Preferences.h"
#include <stdio.h>
#include <sys/stat.h>
#include <vector>

static std::string g_prefsDir = "/data/local/tmp/tamapoke";
void tamapoke_prefs_set_dir(const char *dir) { if (dir && *dir) g_prefsDir = dir; }

std::string Preferences::path() const { return g_prefsDir + "/prefs_" + ns + ".bin"; }

bool Preferences::begin(const char *name, bool readOnly) {
    ns = name ? name : "default";
    ro = readOnly; dirty = false; kv.clear();
    mkdir(g_prefsDir.c_str(), 0755);
    load();
    return true;
}
void Preferences::end() { if (dirty && !ro) save(); dirty = false; }

void Preferences::load() {
    FILE *f = fopen(path().c_str(), "rb");
    if (!f) return;
    // Simple format: [u16 keyLen][key][u32 valLen][val]...
    while (true) {
        uint16_t klen = 0; uint32_t vlen = 0;
        if (fread(&klen, 2, 1, f) != 1) break;
        if (fread(&vlen, 4, 1, f) != 1) break;
        std::string k(klen, '\0'); std::string v(vlen, '\0');
        if (klen && fread(&k[0], 1, klen, f) != klen) break;
        if (vlen && fread(&v[0], 1, vlen, f) != vlen) break;
        kv[k] = v;
    }
    fclose(f);
}
void Preferences::save() {
    std::string tmp = path() + ".tmp";
    FILE *f = fopen(tmp.c_str(), "wb");
    if (!f) return;
    for (auto &it : kv) {
        uint16_t klen = (uint16_t)it.first.size();
        uint32_t vlen = (uint32_t)it.second.size();
        fwrite(&klen, 2, 1, f); fwrite(&vlen, 4, 1, f);
        if (klen) fwrite(it.first.data(), 1, klen, f);
        if (vlen) fwrite(it.second.data(), 1, vlen, f);
    }
    fclose(f);
    rename(tmp.c_str(), path().c_str());
}

void Preferences::clear() { kv.clear(); dirty = true; }
bool Preferences::remove(const char *key) { auto it=kv.find(key?key:""); if(it==kv.end()) return false; kv.erase(it); dirty=true; return true; }
bool Preferences::isKey(const char *key) { return kv.find(key ? key : "") != kv.end(); }

static std::string toBytes(const void *p, size_t n) { return std::string((const char*)p, n); }
size_t Preferences::putBytes(const char *key, const void *value, size_t len) { kv[key?key:""] = toBytes(value,len); dirty=true; return len; }
size_t Preferences::putUChar(const char *k,uint8_t v){ return putBytes(k,&v,sizeof(v)); }
size_t Preferences::putChar(const char *k,int8_t v){ return putBytes(k,&v,sizeof(v)); }
size_t Preferences::putShort(const char *k,int16_t v){ return putBytes(k,&v,sizeof(v)); }
size_t Preferences::putUShort(const char *k,uint16_t v){ return putBytes(k,&v,sizeof(v)); }
size_t Preferences::putInt(const char *k,int32_t v){ return putBytes(k,&v,sizeof(v)); }
size_t Preferences::putUInt(const char *k,uint32_t v){ return putBytes(k,&v,sizeof(v)); }
size_t Preferences::putLong(const char *k,int32_t v){ return putBytes(k,&v,sizeof(v)); }
size_t Preferences::putULong(const char *k,uint32_t v){ return putBytes(k,&v,sizeof(v)); }
size_t Preferences::putULong64(const char *k,uint64_t v){ return putBytes(k,&v,sizeof(v)); }
size_t Preferences::putBool(const char *k,bool v){ uint8_t b=v?1:0; return putBytes(k,&b,1); }
size_t Preferences::putString(const char *k,const char *v){ std::string s=v?v:""; kv[k?k:""]=s; dirty=true; return s.size(); }
size_t Preferences::putString(const char *k,const std::string &v){ kv[k?k:""]=v; dirty=true; return v.size(); }

template<typename T> static T getT(const std::map<std::string,std::string>&kv,const char*key,T def){
    auto it=kv.find(key?key:""); if(it==kv.end()||it->second.size()!=sizeof(T)) return def; T v; memcpy(&v,it->second.data(),sizeof(T)); return v;
}
uint8_t  Preferences::getUChar(const char *k,uint8_t d){ return getT(kv,k,d); }
int8_t   Preferences::getChar(const char *k,int8_t d){ return getT(kv,k,d); }
int16_t  Preferences::getShort(const char *k,int16_t d){ return getT(kv,k,d); }
uint16_t Preferences::getUShort(const char *k,uint16_t d){ return getT(kv,k,d); }
int32_t  Preferences::getInt(const char *k,int32_t d){ return getT(kv,k,d); }
uint32_t Preferences::getUInt(const char *k,uint32_t d){ return getT(kv,k,d); }
int32_t  Preferences::getLong(const char *k,int32_t d){ return getT(kv,k,d); }
uint32_t Preferences::getULong(const char *k,uint32_t d){ return getT(kv,k,d); }
uint64_t Preferences::getULong64(const char *k,uint64_t d){ return getT(kv,k,d); }
bool     Preferences::getBool(const char *k,bool d){ auto it=kv.find(k?k:""); if(it==kv.end()||it->second.empty()) return d; return it->second[0]!=0; }
size_t   Preferences::getString(const char *k,char *buf,size_t maxLen){
    auto it=kv.find(k?k:""); if(it==kv.end()){ if(maxLen) buf[0]=0; return 0; }
    size_t n=it->second.size(); if(n>=maxLen) n=maxLen?maxLen-1:0; memcpy(buf,it->second.data(),n); buf[n]=0; return n;
}
std::string Preferences::getString(const char *k,const std::string &def){ auto it=kv.find(k?k:""); return it==kv.end()?def:it->second; }
size_t Preferences::getBytesLength(const char *k){ auto it=kv.find(k?k:""); return it==kv.end()?0:it->second.size(); }
size_t Preferences::getBytes(const char *k,void *buf,size_t maxLen){ auto it=kv.find(k?k:""); if(it==kv.end()) return 0; size_t n=it->second.size(); if(n>maxLen) n=maxLen; memcpy(buf,it->second.data(),n); return n; }
