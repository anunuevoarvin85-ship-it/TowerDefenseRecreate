#include "AssetFinder.hpp"
#include <cctype>
#include <filesystem>
#include <raylib.h>

namespace {
    namespace fs = std::filesystem;

    std::string Normalize(const std::string& s) {
        std::string out;
        int depth = 0;
        for (char c : s) {
            if (c == '(') { ++depth; continue; }
            if (c == ')') { if (depth > 0) --depth; continue; }
            if (depth > 0) continue;
            if (c == ' ' || c == '_' || c == '-') continue;
            out.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
        }
        return out;
    }

    std::string Lower(const std::string& s) {
        std::string out;
        out.reserve(s.size());
        for (char c : s) out.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
        return out;
    }

    bool HasExtension(const fs::path& path, const char* extensions) {
        const std::string extension = Lower(path.extension().string());
        const std::string list = extensions ? extensions : "";
        std::size_t start = 0;
        while (start < list.size()) {
            const std::size_t end = list.find(';', start);
            const std::string candidate = list.substr(start, end == std::string::npos ? end : end - start);
            if (extension == Lower(candidate)) return true;
            if (end == std::string::npos) break;
            start = end + 1;
        }
        return false;
    }
}

std::string FindAsset(const std::string& root, const std::string& baseName,
                      const char* extensions) {
    const std::string wanted = Normalize(baseName);
    std::string found;

    std::error_code error;
    fs::recursive_directory_iterator file(root, error);
    if (error) {
        TraceLog(LOG_WARNING, "Could not scan asset folder '%s': %s", root.c_str(), error.message().c_str());
        return {};
    }

    const fs::recursive_directory_iterator end;
    while (file != end) {
        std::error_code statusError;
        if (file->is_regular_file(statusError) && HasExtension(file->path(), extensions) &&
            Normalize(file->path().stem().string()) == wanted) {
            found = file->path().string();
            break;
        }
        if (statusError)
            TraceLog(LOG_WARNING, "Could not inspect asset in '%s': %s", root.c_str(), statusError.message().c_str());
        file.increment(error);
        if (error) {
            TraceLog(LOG_WARNING, "Error scanning asset folder '%s': %s", root.c_str(), error.message().c_str());
            error.clear();
        }
    }

    if (found.empty())
        TraceLog(LOG_WARNING, "Asset NOT found: '%s' in %s", baseName.c_str(), root.c_str());
    else
        TraceLog(LOG_INFO, "Asset found: '%s' -> %s", baseName.c_str(), found.c_str());
    return found;
}