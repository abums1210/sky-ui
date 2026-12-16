#pragma once

#include "TextLoader.h"
#include <string>
#include <unordered_map>

struct GxtDefaultEntry {
    const char* key;
    const char* values; // "american, french, german, italian, spanish"
};

class GXTConfig {
    static std::string iniPath;
    static std::unordered_map<std::string, plugin::string_t> strings;
    static int currentLanguage;
    static bool ready;

public:
    static void Init();
    static void InstallHook();
    static void GenerateDefault();
    static void Load(int language);
    static void Clear();
    static bool IsOwnedKey(const char* key);
    static const plugin::char_t* TryGet(const char* key);
    static const plugin::char_t* Get(const char* key);
};
