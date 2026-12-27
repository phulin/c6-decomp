#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class MinorCivBonus final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_MinorCivBonusTypeHash;
    ::String::Basic m_MinorCivBonusType;
    ::String::Basic m_Name;
public:
    // XP2 declaration 0x223ecc0
    MinorCivBonus() = default;
    // XP2 declaration 0x227df30
    // XP2 declaration 0x227df60
    virtual ~MinorCivBonus();
    MinorCivBonus(const GameCore::Definition::MinorCivBonus &);
    MinorCivBonus(GameCore::Definition::MinorCivBonus &&);
    GameCore::Definition::MinorCivBonus & operator=(const GameCore::Definition::MinorCivBonus &);
    GameCore::Definition::MinorCivBonus & operator=(GameCore::Definition::MinorCivBonus &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223ed20
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20e9ef0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e5c80
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20e95c0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231cf30
    const char * GetTypeName() const;
    // XP2 declaration 0x2c606f0
    const char * GetMinorCivBonusType() const;
    // XP2 declaration 0x2c607a0
    uint32 GetMinorCivBonusTypeHash() const;
    // XP2 declaration 0x2202740
    void SetMinorCivBonusType(const char * minorCivBonusType);
    // XP2 declaration 0x295e370
    const char * GetName() const;
    // XP2 declaration 0x2202780
    void SetName(const char * name);
    // XP2 declaration 0x231cf00
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
