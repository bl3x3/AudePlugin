#pragma once
#include <string>
namespace AudeX {

namespace FileTool {
std::string readFile(const std::string &file_name);
bool saveAsFile(const std::string& data, const std::string& path);
}

}
