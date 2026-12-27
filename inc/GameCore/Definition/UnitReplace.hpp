#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class UnitReplace final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CivUniqueUnitTypeHash;
    ::String::Basic m_CivUniqueUnitType;
    ::String::Basic m_ReplacesUnitType;
    const GameCore::Definition::Unit * m_BaseUnitReference;
    const GameCore::Definition::Unit * m_ReplacementUnitReference;
public:
    // XP2 declaration 0x2276a30
    UnitReplace() = default;
    // XP2 declaration 0x2281990
    // XP2 declaration 0x22819c0
    virtual ~UnitReplace();
    UnitReplace(const GameCore::Definition::UnitReplace &);
    UnitReplace(GameCore::Definition::UnitReplace &&);
    GameCore::Definition::UnitReplace & operator=(const GameCore::Definition::UnitReplace &);
    GameCore::Definition::UnitReplace & operator=(GameCore::Definition::UnitReplace &&);
    // XP2 declaration 0x23245c0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2276a90
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2316250
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2316780
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231f1d0
    const char * GetTypeName() const;
    const char * GetCivUniqueUnitType() const;
    uint32 GetCivUniqueUnitTypeHash() const;
    // XP2 declaration 0x221de70
    void SetCivUniqueUnitType(const char * civUniqueUnitType);
    const char * GetReplacesUnitType() const;
    // XP2 declaration 0x221deb0
    void SetReplacesUnitType(const char * replacesUnitType);
    // XP2 declaration 0x294d1f0
    const GameCore::Definition::Unit * GetBaseUnitReference() const;
    // XP2 declaration 0x23256c0
    void SetBaseUnitReference(const GameCore::Definition::Unit * baseUnitReference);
    // XP2 declaration 0x26aeb80
    const GameCore::Definition::Unit * GetReplacementUnitReference() const;
    // XP2 declaration 0x23256f0
    void SetReplacementUnitReference(const GameCore::Definition::Unit * replacementUnitReference);
    // XP2 declaration 0x231f1a0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
