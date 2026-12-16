#include "ConfigHelper.h"
#include <windows.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

ConfigHelper::ConfigHelper(const std::string& iniPath) : path(iniPath) {}

bool ConfigHelper::Exists() const {
    DWORD attr = GetFileAttributesA(path.c_str());
    return (attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY));
}

void ConfigHelper::StoreComment(const char* sec, const char* key, const char* comment) {
    std::string mapKey;
    if (!comment || comment[0] == '\0') return;
    mapKey = std::string(sec) + "|" + key;
    m_comments[mapKey] = comment;
}

int ConfigHelper::ReadInt(const char* sec, const char* key, int def) const {
    if (path.empty()) return def;
    return GetPrivateProfileIntA(sec, key, def, path.c_str());
}

int ConfigHelper::ReadClampedInt(const char* sec, const char* key, int def, int lo, int hi) const {
    return std::clamp(ReadInt(sec, key, def), lo, hi);
}

bool ConfigHelper::ReadBool(const char* sec, const char* key, bool def) const {
    return ReadInt(sec, key, def ? 1 : 0) != 0;
}

float ConfigHelper::ReadFloat(const char* sec, const char* key, float def) const {
    char buf[64] = {};
    char* end = nullptr;
    float parsed = 0.0f;
    if (path.empty()) return def;
    if (GetPrivateProfileStringA(sec, key, "", buf, sizeof(buf), path.c_str()) > 0) {
        parsed = std::strtof(buf, &end);
        while (end && (*end == ' ' || *end == '\t')) ++end;
        if (end != buf && std::isfinite(parsed) && (*end == '\0' || *end == ';'))
            return parsed;
    }
    return def;
}

float ConfigHelper::ReadClampedFloat(const char* sec, const char* key, float def, float lo, float hi) const {
    char buf[64] = {};
    char* end = nullptr;
    float parsed = 0.0f;
    if (path.empty()) return def;
    if (GetPrivateProfileStringA(sec, key, "", buf, sizeof(buf), path.c_str()) > 0) {
        parsed = std::strtof(buf, &end);
        while (end && (*end == ' ' || *end == '\t')) ++end;
        if (end != buf && std::isfinite(parsed) && (*end == '\0' || *end == ';'))
            return std::clamp(parsed, lo, hi);
    }
    return def;
}

CVector2D ConfigHelper::ReadVec(const char* sec, const char* key, CVector2D def) const {
    char buf[128] = {};
    float x = 0.0f, y = 0.0f;
    if (path.empty()) return def;
    if (GetPrivateProfileStringA(sec, key, "", buf, sizeof(buf), path.c_str()) > 0) {
        if (sscanf_s(buf, "%f %f", &x, &y) == 2)
            return CVector2D(x, y);
    }
    return def;
}

CRect ConfigHelper::ReadRect(const char* sec, const char* key, CRect def) const {
    char buf[256] = {};
    float left = 0.0f, top = 0.0f, right = 0.0f, bottom = 0.0f;
    if (path.empty()) return def;
    if (GetPrivateProfileStringA(sec, key, "", buf, sizeof(buf), path.c_str()) > 0) {
        if (sscanf_s(buf, "%f %f %f %f", &left, &top, &right, &bottom) == 4)
            return CRect(left, top, right, bottom);
    }
    return def;
}

CRGBA ConfigHelper::ReadRGBA(const char* sec, const char* key, CRGBA def) const {
    char buf[128] = {};
    int r = 0, g = 0, b = 0, a = 255;
    if (path.empty()) return def;
    if (GetPrivateProfileStringA(sec, key, "", buf, sizeof(buf), path.c_str()) > 0) {
        if (sscanf_s(buf, "%d %d %d %d", &r, &g, &b, &a) >= 3)
            return CRGBA(static_cast<unsigned char>(std::clamp(r, 0, 255)),
                         static_cast<unsigned char>(std::clamp(g, 0, 255)),
                         static_cast<unsigned char>(std::clamp(b, 0, 255)),
                         static_cast<unsigned char>(std::clamp(a, 0, 255)));
    }
    return def;
}

std::string ConfigHelper::ReadString(const char* sec, const char* key, const std::string& def) const {
    char buf[512] = {};
    size_t hashPos = 0;
    std::string s;
    if (path.empty()) return def;
    if (GetPrivateProfileStringA(sec, key, def.c_str(), buf, sizeof(buf), path.c_str()) > 0) {
        s = buf;
        hashPos = s.find('#');
        if (hashPos != std::string::npos) {
            s = s.substr(0, hashPos);
            while (!s.empty() && isspace(static_cast<unsigned char>(s.back())))
                s.pop_back();
        }
        return s;
    }
    return def;
}

bool ConfigHelper::WriteRaw(const char* sec, const char* key, const char* val, const char* comment) {
    if (path.empty()) return false;
    StoreComment(sec, key, comment);
    return WritePrivateProfileStringA(sec, key, val, path.c_str()) != 0;
}

void ConfigHelper::WriteInt(const char* sec, const char* key, int val, const char* comment) {
    char buf[64] = {};
    sprintf_s(buf, "%d", val);
    WriteRaw(sec, key, buf, comment);
}

void ConfigHelper::WriteFloat(const char* sec, const char* key, float val, const char* comment) {
    char buf[64] = {};
    sprintf_s(buf, "%.2f", val);
    WriteRaw(sec, key, buf, comment);
}

void ConfigHelper::WriteVec(const char* sec, const char* key, CVector2D val, const char* comment) {
    char buf[128] = {};
    sprintf_s(buf, "%.2f %.2f", val.x, val.y);
    WriteRaw(sec, key, buf, comment);
}

void ConfigHelper::WriteRect(const char* sec, const char* key, CRect val, const char* comment) {
    char buf[256] = {};
    sprintf_s(buf, "%.2f %.2f %.2f %.2f", val.left, val.top, val.right, val.bottom);
    WriteRaw(sec, key, buf, comment);
}

void ConfigHelper::WriteRGBA(const char* sec, const char* key, CRGBA val, const char* comment) {
    char buf[128] = {};
    sprintf_s(buf, "%d %d %d %d", val.r, val.g, val.b, val.a);
    WriteRaw(sec, key, buf, comment);
}

void ConfigHelper::WriteString(const char* sec, const char* key, const std::string& val, const char* comment) {
    WriteRaw(sec, key, val.c_str(), comment);
}

int ConfigHelper::ReadIntArray(const char* sec, const char* key, int16_t* out, int count, const int16_t* def) const {
    char buf[4096] = {};
    int parsed = 0;
    char *ctx = nullptr, *tok = nullptr;
    if (!path.empty() && GetPrivateProfileStringA(sec, key, "", buf, sizeof(buf), path.c_str()) > 0) {
        tok = strtok_s(buf, ", \t", &ctx);
        while (tok && parsed < count) {
            out[parsed++] = static_cast<int16_t>(atoi(tok));
            tok = strtok_s(nullptr, ", \t", &ctx);
        }
        return parsed;
    }
    if (def)
        memcpy(out, def, count * sizeof(int16_t));
    return 0;
}

void ConfigHelper::WriteIntArray(const char* sec, const char* key, const int16_t* arr, int count, const char* comment) {
    int i = 0;
    char num[16] = {};
    std::string s;
    for (i = 0; i < count; i++) {
        if (i > 0) s += ", ";
        sprintf_s(num, "%d", arr[i]);
        s += num;
    }
    WriteRaw(sec, key, s.c_str(), comment);
}

void ConfigHelper::Format(const std::string& headerComments) {
    FILE* f = nullptr;
    bool firstSection = true;
    char line[512] = {};
    size_t eqPos = 0, end = 0;
    std::string content, l, currentSection, mapKey, keyName;
    std::map<std::string, std::string>::iterator it;

    fopen_s(&f, path.c_str(), "r");
    if (!f) return;

    if (!headerComments.empty()) {
        content += headerComments;
        if (headerComments.back() != '\n')
            content += "\n";
    }

    while (fgets(line, sizeof(line), f)) {
        l = line;
        if (l[0] == ';' || l[0] == '#')
            continue;
        if (l[0] == '[') {
            if (!firstSection)
                content += "\n";
            firstSection = false;
            end = l.find(']');
            if (end != std::string::npos)
                currentSection = l.substr(1, end - 1);
            content += l;
            continue;
        }
        eqPos = l.find('=');
        if (eqPos != std::string::npos && !currentSection.empty()) {
            keyName = l.substr(0, eqPos);
            while (!keyName.empty() && isspace(static_cast<unsigned char>(keyName.back())))
                keyName.pop_back();
            mapKey = currentSection + "|" + keyName;
            it = m_comments.find(mapKey);
            if (it != m_comments.end() && !it->second.empty())
                content += "; " + it->second + "\n";
        }
        content += l;
    }
    fclose(f);

    f = nullptr;
    fopen_s(&f, path.c_str(), "w");
    if (f) {
        fputs(content.c_str(), f);
        fclose(f);
    }
}
