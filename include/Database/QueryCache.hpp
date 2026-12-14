#pragma once

#include <string>
#include <unordered_map>

namespace Database {

class IDatabaseConnection1;
class IDatabaseQuery1;

// Linux XP2 DWARF 0xb342dc4.
class QueryCache {
    // XP2 uses std::MSVC2012::unordered_map with libc++ strings. The host
    // container preserves the key and value types but has a different ABI.
    using QueryMap = std::unordered_map<std::string, IDatabaseQuery1*>;

    IDatabaseConnection1& m_db;  // XP2 0x0
    QueryMap m_Queries;          // XP2 0x8

    QueryCache(const QueryCache&);
    QueryCache& operator=(const QueryCache&);

public:
    QueryCache(IDatabaseConnection1&);
    ~QueryCache();
};

} // namespace Database
