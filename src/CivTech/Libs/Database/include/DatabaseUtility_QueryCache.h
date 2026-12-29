#pragma once

#include <functional>
#include <memory>
#include <string>
#include <utility>
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"

namespace Database { class IDatabaseConnection1; }
namespace Database { class IDatabaseQuery1; }

namespace Database {

class QueryCache {
    using QueryMap = std::MSVC2012::unordered_map<std::basic_string<char>, ::Database::IDatabaseQuery1 *, std::MSVC2012::hash<std::basic_string<char> >, std::equal_to<std::basic_string<char> >, std::allocator<std::pair<const std::basic_string<char>, ::Database::IDatabaseQuery1 *> > >;
    ::Database::IDatabaseConnection1 & m_db;
    ::Database::QueryCache::QueryMap m_Queries;
public:
    QueryCache(::Database::IDatabaseConnection1 &);
    ~QueryCache();
    void Clear();
    void Clear(const std::string &);
    ::Database::IDatabaseConnection1 & Connection();
    ::Database::IDatabaseQuery1 * Get(const std::string &);
    ::Database::IDatabaseQuery1 * Prepare(const std::string &, const char *, int);
    const char * ErrorMessage() const;
private:
    QueryCache(const ::Database::QueryCache &);
    ::Database::QueryCache & operator=(const ::Database::QueryCache &);
};

} // namespace Database
