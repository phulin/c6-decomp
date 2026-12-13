#pragma once

#include <cstdint>
#include <filesystem>
#include <string>

struct sqlite3;
struct sqlite3_stmt;

namespace c6::rules {

// Local adapter for immutable gameplay.sqlite exports. Only use constant,
// application-owned queries. Keep the catalog alive until its queries finish.
class Catalog {
public:
    explicit Catalog(const std::filesystem::path& file);
    ~Catalog();
    Catalog(const Catalog&) = delete;
    Catalog& operator=(const Catalog&) = delete;
private:
    friend class Query;
    sqlite3* db_ = nullptr;
};

class Query {
public:
    Query(const Catalog&, const char* sql);
    ~Query();
    Query(const Query&) = delete;
    Query& operator=(const Query&) = delete;
    bool Next();
    [[nodiscard]] std::int32_t Integer(int column) const;
    [[nodiscard]] bool Boolean(int column) const;
    [[nodiscard]] std::string Text(int column) const;
private:
    sqlite3* db_;
    sqlite3_stmt* statement_ = nullptr;
    bool done_ = false;
};

} // namespace c6::rules
