#pragma once
#include <plugin.h>
#include <string>
#include <map>
#include <cstdint>

class ConfigHelper {
    std::string path;
    std::map<std::string, std::string> m_comments;
    void StoreComment(const char* sec, const char* key, const char* comment);
public:
    explicit ConfigHelper(const std::string& iniPath);

    int ReadInt(const char* sec, const char* key, int def) const;
    int ReadClampedInt(const char* sec, const char* key, int def, int lo, int hi) const;
    bool ReadBool(const char* sec, const char* key, bool def) const;
    float ReadFloat(const char* sec, const char* key, float def) const;
    float ReadClampedFloat(const char* sec, const char* key, float def, float lo, float hi) const;
    CVector2D ReadVec(const char* sec, const char* key, CVector2D def) const;
    CRect ReadRect(const char* sec, const char* key, CRect def) const;
    CRGBA ReadRGBA(const char* sec, const char* key, CRGBA def) const;
    std::string ReadString(const char* sec, const char* key, const std::string& def) const;
    int ReadIntArray(const char* sec, const char* key, int16_t* out, int count, const int16_t* def) const;

    bool WriteRaw(const char* sec, const char* key, const char* val, const char* comment = nullptr);
    void WriteInt(const char* sec, const char* key, int val, const char* comment = nullptr);
    void WriteFloat(const char* sec, const char* key, float val, const char* comment = nullptr);
    void WriteVec(const char* sec, const char* key, CVector2D val, const char* comment = nullptr);
    void WriteRect(const char* sec, const char* key, CRect val, const char* comment = nullptr);
    void WriteRGBA(const char* sec, const char* key, CRGBA val, const char* comment = nullptr);
    void WriteString(const char* sec, const char* key, const std::string& val, const char* comment = nullptr);
    void WriteIntArray(const char* sec, const char* key, const int16_t* arr, int count, const char* comment = nullptr);

    bool Exists() const;
    void Format(const std::string& headerComments = "");
};
