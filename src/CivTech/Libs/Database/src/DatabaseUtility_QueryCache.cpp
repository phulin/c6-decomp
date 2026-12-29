#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "CivTech/Libs/Database/include/DatabaseUtility_QueryCache.h"

namespace Database {

QueryCache::QueryCache(IDatabaseConnection1& db) : m_db(db) {}
QueryCache::~QueryCache() { Clear(); }
IDatabaseConnection1& QueryCache::Connection() { return m_db; }

void QueryCache::Clear() {
    for (auto& query : m_Queries) QueryPtr release(query.second);
    m_Queries.clear();
}

void QueryCache::Clear(const std::string& key) {
    auto it = m_Queries.find(key);
    if (it != m_Queries.end()) {
        QueryPtr release(it->second);
        m_Queries.erase(it);
    }
}

IDatabaseQuery1* QueryCache::Get(const std::string& key) {
    auto it = m_Queries.find(key);
    if (it == m_Queries.end()) return nullptr;
    it->second->Reset();
    return it->second;
}

IDatabaseQuery1* QueryCache::Prepare(const std::string& key, const char* sql, int length) {
    Clear(key);
    auto* query = m_db.Query(sql, length);
    if (query) m_Queries.emplace(key, query);
    return query;
}

} // namespace Database
