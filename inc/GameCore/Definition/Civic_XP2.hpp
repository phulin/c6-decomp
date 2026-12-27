#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Civic_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CivicTypeHash;
    ::String::Basic m_CivicType;
    bool m_HiddenUntilPrereqComplete : 1;
    bool m_RandomPrereqs : 1;
public:
    // XP2 declaration 0x22298e0
    Civic_XP2() = default;
    // XP2 declaration 0x2279cd0
    // XP2 declaration 0x2279d00
    virtual ~Civic_XP2();
    Civic_XP2(const GameCore::Definition::Civic_XP2 &);
    Civic_XP2(GameCore::Definition::Civic_XP2 &&);
    GameCore::Definition::Civic_XP2 & operator=(const GameCore::Definition::Civic_XP2 &);
    GameCore::Definition::Civic_XP2 & operator=(GameCore::Definition::Civic_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2229920
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b66d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22b6c00
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b300
    const char * GetTypeName() const;
    const char * GetCivicType() const;
    uint32 GetCivicTypeHash() const;
    // XP2 declaration 0x21ef810
    void SetCivicType(const char * civicType);
    // XP2 declaration 0x2a81130
    bool IsHiddenUntilPrereqComplete() const;
    // XP2 declaration 0x2229930
    void SetIsHiddenUntilPrereqComplete(bool hiddenUntilPrereqComplete);
    // XP2 declaration 0x297af70
    bool IsRandomPrereqs() const;
    // XP2 declaration 0x2229940
    void SetIsRandomPrereqs(bool randomPrereqs);
    // XP2 declaration 0x231b2d0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
