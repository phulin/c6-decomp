#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~CorporationName();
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
