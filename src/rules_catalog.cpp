#include "c6/rules_catalog.hpp"

#include <stdexcept>
#include <utility>

#if __has_include(<sqlite3.h>)
#include <sqlite3.h>
#else
// The Linux runtime package exports this public C ABI without the development headers.
extern "C" {
int sqlite3_open_v2(const char*, sqlite3**, int, const char*);
int sqlite3_close(sqlite3*);
const char* sqlite3_errmsg(sqlite3*);
int sqlite3_prepare_v2(sqlite3*, const char*, int, sqlite3_stmt**, const char**);
int sqlite3_finalize(sqlite3_stmt*);
int sqlite3_step(sqlite3_stmt*);
int sqlite3_column_type(sqlite3_stmt*, int);
long long sqlite3_column_int64(sqlite3_stmt*, int);
const unsigned char* sqlite3_column_text(sqlite3_stmt*, int);
int sqlite3_column_bytes(sqlite3_stmt*, int);
}
constexpr int SQLITE_OPEN_READONLY = 1, SQLITE_OPEN_URI = 64;
constexpr int SQLITE_INTEGER = 1, SQLITE_TEXT = 3;
constexpr int SQLITE_OK = 0, SQLITE_ROW = 100, SQLITE_DONE = 101;
#endif

namespace c6::rules {

Catalog::Catalog(const std::filesystem::path& file) {
    // Encode filename delimiters before adding the immutable URI parameter.
    std::string uri = "file:";
    for (const char c : std::filesystem::absolute(file).string()) {
        switch (c) {
        case '\0': throw std::invalid_argument("invalid rules catalog filename");
        case '?': uri += "%3F"; break;
        case '#': uri += "%23"; break;
        case '%': uri += "%25"; break;
        default: uri += c;
        }
    }
    uri += "?immutable=1";
    if (sqlite3_open_v2(uri.c_str(), &db_, SQLITE_OPEN_READONLY | SQLITE_OPEN_URI, nullptr) != SQLITE_OK) {
        const std::runtime_error error(sqlite3_errmsg(db_));
        sqlite3_close(db_);
        throw error;
    }
}

Catalog::~Catalog() { sqlite3_close(db_); }

Query::Query(const Catalog& catalog, const char* sql) : db_(catalog.db_) {
    if (sqlite3_prepare_v2(db_, sql, -1, &statement_, nullptr) != SQLITE_OK || !statement_)
        throw std::runtime_error(sqlite3_errmsg(db_));
}

Query::~Query() { sqlite3_finalize(statement_); }

bool Query::Next() {
    if (done_) return false;
    const auto result = sqlite3_step(statement_);
    if (result == SQLITE_ROW) return true;
    if (result != SQLITE_DONE) throw std::runtime_error(sqlite3_errmsg(db_));
    done_ = true;
    return false;
}

std::int32_t Query::Integer(int column) const {
    if (sqlite3_column_type(statement_, column) != SQLITE_INTEGER)
        throw std::runtime_error("expected integer in rules catalog");
    const auto value = sqlite3_column_int64(statement_, column);
    if (!std::in_range<std::int32_t>(value)) throw std::runtime_error("rules integer out of range");
    return static_cast<std::int32_t>(value);
}

bool Query::Boolean(int column) const {
    const auto value = Integer(column);
    if (value != 0 && value != 1) throw std::runtime_error("expected boolean in rules catalog");
    return value != 0;
}

std::string Query::Text(int column) const {
    if (sqlite3_column_type(statement_, column) != SQLITE_TEXT)
        throw std::runtime_error("expected text in rules catalog");
    const auto* value = reinterpret_cast<const char*>(sqlite3_column_text(statement_, column));
    if (!value) throw std::runtime_error(sqlite3_errmsg(db_));
    std::string text(value, sqlite3_column_bytes(statement_, column));
    if (text.find('\0') != std::string::npos) throw std::runtime_error("embedded null in rules text");
    return text;
}

} // namespace c6::rules
