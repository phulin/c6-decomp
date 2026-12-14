#pragma once

#include <list>
#include <string>

namespace Database {

class IDatabaseConnection1;

// Linux XP2 DWARF 0xb342a0e.
class XMLSerializer {
    using PackageTagTableList = std::list<std::string>;

    // XP2 DWARF only forward declares XML::Document (DIE 0xb342edd).
    // Omitted by-value field at 0x0: XML::Document m_kXmlDocument.
    // Offsets describe XP2 only. Host strings and lists also use the host ABI.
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
