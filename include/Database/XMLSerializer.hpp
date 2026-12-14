#pragma once

#include "XML/Document.hpp"

#include <list>
#include <string>

namespace Database {

class IDatabaseConnection1;

// Linux XP2 DWARF 0xb342a0e.
class XMLSerializer {
    using PackageTagTableList = std::list<std::string>;

    // Native offsets. The host list and string ABI can differ from XP2.
    XML::Document m_kXmlDocument;              // 0x0
    char m_szErrorMessage[512];                // 0x50
    IDatabaseConnection1& m_db;                // 0x250
    const char* m_szDebugIdentifier;           // 0x258
    bool m_bConvertBooleanLiterals;            // 0x260
    PackageTagTableList m_lstPackageTagTables; // 0x268
    std::string m_szPackageTag;                // 0x280

    XMLSerializer(const XMLSerializer&);
    XMLSerializer& operator=(const XMLSerializer&);

public:
    XMLSerializer(IDatabaseConnection1&, bool);
    ~XMLSerializer();
};

} // namespace Database
