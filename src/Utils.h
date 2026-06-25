#pragma once
#include <string>
#include <fstream>

// Read entire file contents into out string. Returns true on success.
inline bool readFileToString(const std::string& path, std::string& out) {
    std::ifstream ifs(path);
    if (!ifs) return false;
    out.assign((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
    return true;
}
