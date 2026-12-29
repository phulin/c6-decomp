#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class CorporationName final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_ID;
    ::String::Basic m_NameType;
    ::String::Basic m_TextKey;
public:
    // XP2 declaration 0x222b4a0
    CorporationName() = default;
    // XP2 declaration 0x227a420
    // XP2 declaration 0x227a450
    CorporationName(const GameCore::Definition::CorporationName &);
    CorporationName(GameCore::Definition::CorporationName &&);
    GameCore::Definition::CorporationName & operator=(const GameCore::Definition::CorporationName &);
    GameCore::Definition::CorporationName & operator=(GameCore::Definition::CorporationName &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222b500
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22bafa0
    void SetCollectionIndex(uint32 index);
    int32 GetID() const;
    // XP2 declaration 0x222b510
    void SetID(int32 iD);
    const char * GetNameType() const;
    // XP2 declaration 0x21f1a30
    void SetNameType(const char * nameType);
    const char * GetTextKey() const;
    // XP2 declaration 0x21f1a50
    void SetTextKey(const char * textKey);
    // XP2 declaration 0x231b5d0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CorporationName; }

namespace GameCore::Definition {

class CorporationNameCollectionBuilder {
public:
    // XP2 declaration 0x21f1a70
    static GameCore::Definition::CorporationName * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f1b30
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f1b40
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::CorporationName::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CorporationName::SetID(int32 iD) {
    this->m_ID = iD;
}
inline void GameCore::Definition::CorporationName::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void CorporationName::SetNameType(const char * nameType) {
    if (nameType) {
        m_NameType = nameType;
    } else {
        m_NameType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void CorporationName::SetTextKey(const char * textKey) {
    if (textKey) {
        m_TextKey = textKey;
    } else {
        m_TextKey.Empty();
    }
}
}
namespace GameCore::Definition {
inline void CorporationName::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * CorporationNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CorporationNames";
}
}
namespace GameCore::Definition {
inline const char * CorporationNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ID, NameType, TextKey FROM CorporationNames ORDER BY rowid";
}
}
