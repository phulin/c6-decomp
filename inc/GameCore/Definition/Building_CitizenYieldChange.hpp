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

class Building_CitizenYieldChange final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_BuildingTypeHash;
    uint32 m_YieldTypeHash;
    int32 m_YieldChange;
    ::String::Basic m_BuildingType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x2226f30
    Building_CitizenYieldChange() = default;
    // XP2 declaration 0x22794f0
    // XP2 declaration 0x2279520
    virtual ~Building_CitizenYieldChange();
    Building_CitizenYieldChange(const GameCore::Definition::Building_CitizenYieldChange &);
    Building_CitizenYieldChange(GameCore::Definition::Building_CitizenYieldChange &&);
    GameCore::Definition::Building_CitizenYieldChange & operator=(const GameCore::Definition::Building_CitizenYieldChange &);
    GameCore::Definition::Building_CitizenYieldChange & operator=(GameCore::Definition::Building_CitizenYieldChange &&);
    // XP2 declaration 0x2284700
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2226f90
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b14d0
    void SetCollectionIndex(uint32 index);
    const char * GetBuildingType() const;
    uint32 GetBuildingTypeHash() const;
    // XP2 declaration 0x21edb80
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2bf69a0
    int32 GetYieldChange() const;
    // XP2 declaration 0x2226fa0
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x2bf6990
    uint32 GetYieldTypeHash() const;
    // XP2 declaration 0x21edbc0
    void SetYieldType(const char * yieldType);
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x22875c0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231b000
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
