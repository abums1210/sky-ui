#pragma once
// SKYUI_GALLERY_ANY_FILENAME_V4_FIXED
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <limits>
#include <string>
#include <vector>

namespace skyui {
inline int GalleryId(const std::string& name) {
    constexpr const char* prefix = "gallery";
    if (name.size() < 12 || name.compare(0, 7, prefix) || name.compare(name.size() - 4, 4, ".jpg")) return 0;
    int id = 0;
    for (size_t i = 7; i < name.size() - 4; ++i) {
        const int digit = name[i] - '0';
        if (digit < 0 || digit > 9 || id > (std::numeric_limits<int>::max() - digit) / 10) return 0;
        id = id * 10 + digit;
    }
    return id > 0 && name == "gallery" + std::to_string(id) + ".jpg" ? id : 0;
}
inline std::string GalleryLowerASCII(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}
inline std::vector<std::filesystem::path> ScanGalleryFiles(const std::filesystem::path& directory) {
    std::vector<std::filesystem::path> result;
    std::error_code ec;
    std::filesystem::directory_iterator it(directory, ec), end;
    while (!ec && it != end) {
        std::error_code entryError;
        if (it->is_regular_file(entryError) && !entryError) {
            const auto extension = GalleryLowerASCII(it->path().extension().string());
            if (extension == ".jpg" ||
                extension == ".jpeg" ||
                extension == ".png" ||
                extension == ".bmp" ||
                extension == ".tga")
                result.push_back(it->path());
        }
        it.increment(ec);
    }
    std::sort(result.begin(), result.end(), [](const auto& a, const auto& b) {
        const auto an = GalleryLowerASCII(a.filename().string());
        const auto bn = GalleryLowerASCII(b.filename().string());
        const int ai = GalleryId(an);
        const int bi = GalleryId(bn);
        if (ai && bi) return ai < bi;
        if (ai != 0 || bi != 0) return ai != 0;
        if (an != bn) return an < bn;
        return a.native() < b.native();
    });
    return result;
}
}