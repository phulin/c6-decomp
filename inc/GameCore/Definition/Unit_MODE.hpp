#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Unit_MODE final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_UnitTypeHash;
    int32 m_ActionCharges;
    ::String::Basic m_UnitType;
public:
    // XP2 declaration 0x2277230
    Unit_MODE() = default;
    // XP2 declaration 0x2281ae0
    // XP2 declaration 0x2281b10
    virtual ~Unit_MODE();
    Unit_MODE(const GameCore::Definition::Unit_MODE &);
    Unit_MODE(GameCore::Definition::Unit_MODE &&);
    GameCore::Definition::Unit_MODE & operator=(const GameCore::Definition::Unit_MODE &);
    GameCore::Definition::Unit_MODE & operator=(GameCore::Definition::Unit_MODE &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2277270
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23101f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21d7440
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ed50
    const char * GetTypeName() const;
    // XP2 declaration 0x21d64a0
    int32 GetActionCharges() const;
    // XP2 declaration 0x2277280
    void SetActionCharges(int32 actionCharges);
    const char * GetUnitType() const;
    uint32 GetUnitTypeHash() const;
    // XP2 declaration 0x221e490
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x231ed20
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
