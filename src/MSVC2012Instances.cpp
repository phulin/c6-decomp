#include "MSVC2012.inl"

using StringMap = std::MSVC2012::unordered_map<std::string, std::string, std::MSVC2012::hash<std::string>,
    std::equal_to<std::string>, std::allocator<std::pair<const std::string, std::string>>>;
template std::string& StringMap::operator[](const std::string&);
