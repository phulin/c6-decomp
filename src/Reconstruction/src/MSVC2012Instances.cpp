#include "Reconstruction/src/MSVC2012.inl"

using StringMap = std::MSVC2012::unordered_map<std::string, std::string, std::MSVC2012::hash<std::string>,
    std::equal_to<std::string>, std::allocator<std::pair<const std::string, std::string>>>;
template std::string& StringMap::operator[](const std::string&);

#ifndef C6_STD_HASH
using StringHash = std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::string, std::string,
    std::MSVC2012::Detail::_Uhash_compare<std::string, std::MSVC2012::hash<std::string>, std::equal_to<std::string>>,
    std::allocator<std::pair<const std::string, std::string>>, false>>;
// Linux XP2 RVA 0x20f3160
template StringHash::const_iterator StringHash::end() const;
// Linux XP2 RVA 0x20f3150
template StringHash::const_iterator StringHash::find(const std::string&) const;
#endif
