#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Happiness_XP1 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_HappinessTypeHash;
    int32 m_IdentityPerTurnChange;
    ::String::Basic m_HappinessType;
public:
    // XP2 declaration 0x22398c0
    Happiness_XP1() = default;
    // XP2 declaration 0x227d150
    // XP2 declaration 0x227d180
    virtual ~Happiness_XP1();
    Happiness_XP1(const GameCore::Definition::Happiness_XP1 &);
    Happiness_XP1(GameCore::Definition::Happiness_XP1 &&);
    GameCore::Definition::Happiness_XP1 & operator=(const GameCore::Definition::Happiness_XP1 &);
    GameCore::Definition::Happiness_XP1 & operator=(GameCore::Definition::Happiness_XP1 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2239900
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22dc240
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22dc770
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c9d0
    const char * GetTypeName() const;
    const char * GetHappinessType() const;
    uint32 GetHappinessTypeHash() const;
    // XP2 declaration 0x21fe680
    void SetHappinessType(const char * happinessType);
    // XP2 declaration 0x2be5940
    int32 GetIdentityPerTurnChange() const;
    // XP2 declaration 0x2239910
    void SetIdentityPerTurnChange(int32 identityPerTurnChange);
    // XP2 declaration 0x231c9a0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
