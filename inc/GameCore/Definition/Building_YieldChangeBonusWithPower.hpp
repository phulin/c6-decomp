#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Building_YieldChangeBonusWithPower final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_BuildingTypeHash;
    int32 m_YieldChange;
    ::String::Basic m_BuildingType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x2227e20
    Building_YieldChangeBonusWithPower() = default;
    // XP2 declaration 0x2279770
    // XP2 declaration 0x22797a0
    virtual ~Building_YieldChangeBonusWithPower();
    Building_YieldChangeBonusWithPower(const GameCore::Definition::Building_YieldChangeBonusWithPower &);
    Building_YieldChangeBonusWithPower(GameCore::Definition::Building_YieldChangeBonusWithPower &&);
    GameCore::Definition::Building_YieldChangeBonusWithPower & operator=(const GameCore::Definition::Building_YieldChangeBonusWithPower &);
    GameCore::Definition::Building_YieldChangeBonusWithPower & operator=(GameCore::Definition::Building_YieldChangeBonusWithPower &&);
    // XP2 declaration 0x2287c50
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2227e80
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b3420
    void SetCollectionIndex(uint32 index);
    const char * GetBuildingType() const;
    // XP2 declaration 0x289c310
    uint32 GetBuildingTypeHash() const;
    // XP2 declaration 0x21ee7a0
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x289c330
    int32 GetYieldChange() const;
    // XP2 declaration 0x2227e90
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x21ee7e0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x289c320
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2287c70
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231b0d0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
