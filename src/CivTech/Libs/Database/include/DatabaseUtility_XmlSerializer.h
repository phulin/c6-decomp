#pragma once

#include <cstddef>
#include <list>
#include <memory>
#include <sstream>
#include <string>
#include <EASTL/fixed_vector.h>
#include <EASTL/string_view.h>

namespace Database { class IDatabaseConnection1; }
namespace Database { class QueryCache; }
namespace XML { class Traverser; }

#include "CivTech/Libs/XML/XML.h"

namespace Database {

class XMLSerializer {
    using TempStringViewVector = eastl::fixed_vector<eastl::basic_string_view<char>, 16, true, eastl::allocator>;
    enum class Result : int { Success = 0, UnknownError = 1, MismatchedConnection = 2, ParsingFailed = 3, BuildTableFailed = 4, IndexTableFailed = 5, DeleteMissingReferencesFailed = 6, UpdateTableFailed = 7, };
    enum StringType { STRINGTYPE_UNKNOWN = -1, STRINGTYPE_NULL = 0, STRINGTYPE_TEXT = 1, STRINGTYPE_INT = 2, STRINGTYPE_REAL = 3, };
    enum InsertConflictClause { NONE = 0, OR_ABORT = 1, OR_IGNORE = 2, OR_REPLACE = 3, };
    using PackageTagTableList = std::list<std::basic_string<char>, std::allocator<std::basic_string<char> > >;
    XML::Document m_kXmlDocument;
    char m_szErrorMessage[512];
    ::Database::IDatabaseConnection1 & m_db;
    const char * m_szDebugIdentifier;
    bool m_bConvertBooleanLiterals;
    ::Database::XMLSerializer::PackageTagTableList m_lstPackageTagTables;
    std::string m_szPackageTag;
public:
    XMLSerializer(::Database::IDatabaseConnection1 &, bool);
    ~XMLSerializer();
    ::Database::XMLSerializer::Result LoadFromMemory(const char *, char *, size_t);
    ::Database::XMLSerializer::Result LoadFromMemory(const char *, char *, size_t, ::Database::QueryCache &);
    const char * ErrorMessage() const;
    void SetPackageTag(const char *);
    void AddTableToPackageTagList(const char *);
    void RemoveTableFromPackageTagList(const char *);
    void ClearPackageTagList();
protected:
    void SetErrorMessage(const char *);
    ::Database::XMLSerializer::StringType GetStringType(const char *, const size_t);
    bool BuildTable(XML::Traverser &);
    bool IndexTable(XML::Traverser &);
    bool UpdateTable(XML::Traverser &, ::Database::QueryCache &);
    bool DeleteMissingReferences(XML::Traverser &);
    bool InsertRow(XML::Traverser &, ::Database::QueryCache &, const char *, size_t, ::Database::XMLSerializer::InsertConflictClause);
    bool InsertOrIgnoreRow(XML::Traverser &, ::Database::QueryCache &, const char *, size_t);
    bool ReplaceRow(XML::Traverser &, ::Database::QueryCache &, const char *, size_t);
    bool DeleteRow(XML::Traverser &, ::Database::QueryCache &, const char *, size_t);
    bool UpdateRow(XML::Traverser &, ::Database::QueryCache &, const char *, size_t);
    void PostColumnInsert(std::stringstream &, ::Database::XMLSerializer::TempStringViewVector &, const char *, size_t);
private:
    XMLSerializer(const ::Database::XMLSerializer &);
    ::Database::XMLSerializer & operator=(const ::Database::XMLSerializer &);
};

} // namespace Database
