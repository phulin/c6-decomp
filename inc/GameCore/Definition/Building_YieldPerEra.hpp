#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Building_YieldPerEra final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_BuildingTypeHash;
    uint32 m_YieldTypeHash;
    int32 m_YieldChange;
    ::String::Basic m_BuildingType;
    ::String::Basic m_YieldType;
public:
    // XP2 declaration 0x2228330
    Building_YieldPerEra() = default;
    // XP2 declaration 0x2279820
    // XP2 declaration 0x2279850
    virtual ~Building_YieldPerEra();
    Building_YieldPerEra(const GameCore::Definition::Building_YieldPerEra &);
    Building_YieldPerEra(GameCore::Definition::Building_YieldPerEra &&);
    GameCore::Definition::Building_YieldPerEra & operator=(const GameCore::Definition::Building_YieldPerEra &);
    GameCore::Definition::Building_YieldPerEra & operator=(GameCore::Definition::Building_YieldPerEra &&);
    // XP2 declaration 0x2287130
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2228390
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b3a20
    void SetCollectionIndex(uint32 index);
    const char * GetBuildingType() const;
    // XP2 declaration 0x289c3a0
    uint32 GetBuildingTypeHash() const;
    // XP2 declaration 0x21eea60
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x289c3c0
    int32 GetYieldChange() const;
    // XP2 declaration 0x22283a0
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x289c3b0
    uint32 GetYieldTypeHash() const;
    // XP2 declaration 0x21eeaa0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x231b110
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
