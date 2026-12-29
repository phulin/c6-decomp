#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "CivTech/Libs/Database/include/DatabaseUtility_QueryCache.h"
#include "CivTech/Libs/Database/include/DatabaseUtility_XmlSerializer.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include <algorithm>
#include <cstring>
#include <limits>
#include <vector>
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <objidl.h>
#include <xmllite.h>
#pragma comment(lib, "xmllite.lib")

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

XMLSerializer::XMLSerializer(IDatabaseConnection1& db, bool convert)
    : m_szErrorMessage{}, m_db(db), m_szDebugIdentifier(nullptr), m_bConvertBooleanLiterals(convert) {}
XMLSerializer::~XMLSerializer() = default;
const char* XMLSerializer::ErrorMessage() const { return m_szErrorMessage; }
void XMLSerializer::SetErrorMessage(const char* text) {
    ::strncpy_s(m_szErrorMessage, sizeof(m_szErrorMessage), text, _TRUNCATE);
}

namespace {

struct ReleaseInterface {
    void operator()(IUnknown* object) const { object->Release(); }
};

using Fields = std::vector<std::pair<std::string, std::string>>;
struct Element {
    std::string name;
    std::string text;
    Fields attributes;
    std::vector<Element> children;

    std::string attribute(const char* key) const {
        for (const auto& a : attributes) if (!_stricmp(a.first.c_str(), key)) return a.second;
        return {};
    }

    bool flag(const char* key) const {
        const auto value = attribute(key);
        return value == "1" || !_stricmp(value.c_str(), "true");
    }

    Fields columns() const {
        auto result = attributes;
        for (const auto& child : children) result.emplace_back(child.name, child.text);
        return result;
    }
};

std::string ReadString(IXmlReader& reader, bool name) {
    const wchar_t* value = nullptr;
    UINT size = 0;
    const auto status = name ? reader.GetLocalName(&value, &size) : reader.GetValue(&value, &size);
    if (FAILED(status) || !size) return {};
    const int bytes = WideCharToMultiByte(CP_UTF8, 0, value, size, nullptr, 0, nullptr, nullptr);
    std::string text(bytes, 0);
    if (bytes) WideCharToMultiByte(CP_UTF8, 0, value, size, &text[0], bytes, nullptr, nullptr);
    return text;
}

bool ReadDocument(const char* data, size_t size, Element& document) {
    if (!data || !size || size > 0x7fffffff) return false;
    IStream* input = nullptr;
    if (FAILED(CreateStreamOnHGlobal(nullptr, TRUE, &input))) return false;
    std::unique_ptr<IStream, ReleaseInterface> stream(input);
    ULONG written = 0;
    LARGE_INTEGER start = {};
    if (FAILED(stream->Write(data, static_cast<ULONG>(size), &written)) || written != size ||
        FAILED(stream->Seek(start, STREAM_SEEK_SET, nullptr))) return false;
    IXmlReader* raw = nullptr;
    if (FAILED(CreateXmlReader(__uuidof(IXmlReader), reinterpret_cast<void**>(&raw), nullptr))) return false;
    std::unique_ptr<IXmlReader, ReleaseInterface> reader(raw);
    if (FAILED(reader->SetProperty(XmlReaderProperty_DtdProcessing, DtdProcessing_Prohibit)) ||
        FAILED(reader->SetInput(input))) return false;

    std::vector<Element*> stack(1, &document);
    XmlNodeType kind;
    HRESULT status;
    while ((status = reader->Read(&kind)) == S_OK) {
        if (kind == XmlNodeType_Element) {
            auto& nodes = stack.back()->children;
            nodes.emplace_back();
            auto& node = nodes.back();
            node.name = ReadString(*reader, true);
            const bool empty = reader->IsEmptyElement() != FALSE;
            if (reader->MoveToFirstAttribute() == S_OK) {
                do {
                    node.attributes.emplace_back(ReadString(*reader, true), ReadString(*reader, false));
                } while (reader->MoveToNextAttribute() == S_OK);
                reader->MoveToElement();
            }
            if (!empty) stack.push_back(&node);
        } else if (kind == XmlNodeType_EndElement) {
            if (stack.size() == 1) return false;
            stack.pop_back();
        } else if (kind == XmlNodeType_Text || kind == XmlNodeType_CDATA) {
            stack.back()->text += ReadString(*reader, false);
        }
    }
    return status == S_FALSE && stack.size() == 1 && document.children.size() == 1;
}

std::string Quote(const std::string& value, char mark = '"') {
    std::string out(1, mark);
    for (char c : value) {
        if (c == mark) out += mark;
        out += c;
    }
    return out + mark;
}

bool CreateTable(IDatabaseConnection1& db, const Element& table) {
    const auto name = table.attribute("name");
    if (name.empty()) return false;
    std::string sql = "CREATE TABLE " + Quote(name) + " (";
    std::string primary;
    unsigned count = 0;
    for (const auto& col : table.children) {
        if (col.name != "Column") return false;
        const auto key = col.attribute("name");
        if (key.empty()) return false;
        if (count++) sql += ", ";
        sql += Quote(key);
        auto type = col.attribute("type");
        if (!type.empty()) sql += " " + Quote(type);
        if (col.flag("notnull")) sql += " NOT NULL";
        if (col.flag("unique")) sql += " UNIQUE";
        if (col.flag("autoincrement")) sql += " PRIMARY KEY AUTOINCREMENT";
        else if (col.flag("primarykey")) {
            if (!primary.empty()) primary += ", ";
            primary += Quote(key);
        }
        for (const auto& a : col.attributes) {
            if (!_stricmp(a.first.c_str(), "default"))
                sql += " DEFAULT " + Quote(a.second, '\'');
        }
        auto reference = col.attribute("reference");
        if (!reference.empty()) {
            auto dot = reference.find('.');
            if (dot == std::string::npos) return false;
            sql += " REFERENCES " + Quote(reference.substr(0, dot)) + "(" + Quote(reference.substr(dot + 1)) + ")";
        }
    }
    if (!primary.empty()) sql += ", PRIMARY KEY (" + primary + ")";
    sql += ")";
    return count && db.Execute(sql.c_str(), -1);
}

bool CreateIndex(IDatabaseConnection1& db, const Element& index) {
    auto name = index.attribute("name");
    auto table = index.attribute("table");
    if (name.empty() || table.empty() || index.children.empty()) return false;
    std::string sql = index.flag("unique") ? "CREATE UNIQUE INDEX " : "CREATE INDEX ";
    sql += Quote(name) + " ON " + Quote(table) + " (";
    unsigned count = 0;
    for (const auto& column : index.children) {
        if (count++) sql += ", ";
        sql += Quote(column.attribute("name"));
    }
    sql += ")";
    return db.Execute(sql.c_str(), -1);
}

bool RemoveOrphanRows(IDatabaseConnection1& db, const Element& element) {
    const auto parent = element.attribute("table");
    const auto column = element.attribute("column");
    if (parent.empty() || column.empty()) return false;
    QueryPtr tables(db.Query("SELECT name FROM sqlite_master WHERE type = 'table'", -1));
    if (!tables || !db.Execute("BEGIN EXCLUSIVE TRANSACTION", -1)) return false;
    bool success = true;
    while (success && tables->Step()) {
        const std::string table = tables->GetText(0);
        const auto pragma = "PRAGMA foreign_key_list(" + Quote(table) + ")";
        QueryPtr keys(db.Query(pragma.c_str(), -1));
        if (!keys) {
            success = false;
            break;
        }
        while (keys->Step()) {
            const auto* target = keys->GetText(2);
            const auto* key = keys->GetText(3);
            const auto* reference = keys->GetText(4);
            if (!target || !key || !reference || _stricmp(parent.c_str(), target) ||
                _stricmp(column.c_str(), reference)) continue;
            const auto sql = "DELETE FROM " + Quote(table) + " WHERE " + Quote(key) +
                " NOT IN (SELECT " + Quote(column) + " FROM " + Quote(parent) + ")";
            if (!db.Execute(sql.c_str(), -1)) {
                success = false;
                break;
            }
        }
    }
    if (success && db.Execute("COMMIT", -1)) return true;
    db.Execute("ROLLBACK", -1);
    return false;
}

bool ApplyRow(QueryCache& cache, const std::string& table, const Element& row, bool booleans) {
    std::string sql;
    Fields fields;
    if (row.name == "Update" || row.name == "Delete") {
        Fields where;
        if (row.name == "Delete") {
            sql = "DELETE FROM " + Quote(table);
            where = row.attributes;
        } else {
            sql = "UPDATE " + Quote(table) + " SET ";
        }
        for (const auto& part : row.children) {
            if (part.name == "Where") where = part.columns();
            else if (part.name == "Set" && row.name == "Update") fields = part.columns();
            else if (row.name == "Delete") where.emplace_back(part.name, part.text);
            else return false;
        }
        if (row.name == "Update" && fields.empty()) return false;
        for (size_t i = 0; i < fields.size(); ++i) {
            if (i) sql += ", ";
            sql += Quote(fields[i].first) + " = ?";
        }
        for (size_t i = 0; i < where.size(); ++i) {
            sql += i ? " AND " : " WHERE ";
            sql += Quote(where[i].first) + " IS ?";
            fields.push_back(where[i]);
        }
    } else {
        if (row.name == "Row" || row.name == "Insert") sql = "INSERT INTO ";
        else if (row.name == "Replace") sql = "INSERT OR REPLACE INTO ";
        else if (row.name == "InsertOrAbort") sql = "INSERT OR ABORT INTO ";
        else if (row.name == "InsertOrIgnore") sql = "INSERT OR IGNORE INTO ";
        else return false;
        fields = row.columns();
        if (fields.empty()) return false;
        sql += Quote(table) + " (";
        for (size_t i = 0; i < fields.size(); ++i) {
            if (i) sql += ", ";
            sql += Quote(fields[i].first);
        }
        sql += ") VALUES (?";
        for (size_t i = 1; i < fields.size(); ++i) sql += ", ?";
        sql += ")";
    }
    auto* query = cache.Get(sql);
    if (!query) query = cache.Prepare(sql, sql.c_str(), -1);
    if (!query) return false;
    int i = 0;
    for (const auto& field : fields) {
        ++i;
        const auto* text = field.second.c_str();
        if (booleans && (!_stricmp(text, "true") || !_stricmp(text, "false"))) {
            if (!query->Bind(i, !_stricmp(text, "true") ? 1 : 0)) return false;
        } else if (!_stricmp(text, "NULL")) {
            if (!query->BindNULL(i)) return false;
        } else if (!query->BindTextCopy(i, text, static_cast<int>(field.second.size()))) return false;
    }
    return query->Execute();
}

} // namespace

XMLSerializer::Result XMLSerializer::LoadFromMemory(const char* identifier, char* text, size_t size) {
    QueryCache cache(m_db);
    return LoadFromMemory(identifier, text, size, cache);
}

XMLSerializer::Result XMLSerializer::LoadFromMemory(const char* identifier, char* text, size_t size, QueryCache& cache) {
    m_szDebugIdentifier = identifier;
    m_szErrorMessage[0] = 0;
    if (&cache.Connection() != &m_db) return Result::MismatchedConnection;
    if (text && size == static_cast<size_t>(-1)) size = std::strlen(text);
    Element document;
    if (!ReadDocument(text, size, document)) {
        SetErrorMessage("Unable to parse database XML");
        return Result::ParsingFailed;
    }
    const auto& root = document.children.front();
    if (root.name != "GameData" && root.name != "GameInfo" && root.name != "Database") {
        SetErrorMessage("Expected GameData, GameInfo or Database");
        return Result::ParsingFailed;
    }
    for (const auto& table : root.children) {
        if (table.name == "Table") {
            if (!CreateTable(m_db, table)) return Result::BuildTableFailed;
        } else if (table.name == "Index") {
            if (!CreateIndex(m_db, table)) return Result::IndexTableFailed;
        } else if (table.name == "DeleteMissingReferences") {
            if (!RemoveOrphanRows(m_db, table)) return Result::DeleteMissingReferencesFailed;
        } else {
            for (const auto& row : table.children) {
                if (!ApplyRow(cache, table.name, row, m_bConvertBooleanLiterals)) {
                    SetErrorMessage(table.name.c_str());
                    return Result::UpdateTableFailed;
                }
            }
        }
    }
    return Result::Success;
}

} // namespace Database
