#include "lexer/source_file.hpp"

#include <fstream>
#include <sstream>

bool readSourceFile(const std::string& path, std::string& outContent, std::string& outError) {
    // Open in binary mode so byte offsets match the file on disk (no CRLF translation).
    std::ifstream file(path, std::ios::in | std::ios::binary);
    if (!file.is_open()) {
        outError = "failed to open source file: " + path;
        return false;
    }

    std::ostringstream buffer;
    buffer << file.rdbuf();
    if (file.bad() || (!file.eof() && file.fail())) {
        outError = "failed to read source file: " + path;
        return false;
    }

    outContent = buffer.str();
    outError.clear();
    return true;
}
