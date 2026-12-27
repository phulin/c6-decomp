#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class BuildingCondition final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_BuildingTypeHash;
    ::String::Basic m_BuildingType;
    bool m_UnlocksFromEffect : 1;
    const GameCore::Definition::Building * m_BuildingReference;
public:
    // XP2 declaration 0x2226870
    BuildingCondition() = default;
    // XP2 declaration 0x22793b0
    // XP2 declaration 0x22793e0
    virtual ~BuildingCondition();
    BuildingCondition(const GameCore::Definition::BuildingCondition &);
    BuildingCondition(GameCore::Definition::BuildingCondition &&);
    GameCore::Definition::BuildingCondition & operator=(const GameCore::Definition::BuildingCondition &);
    GameCore::Definition::BuildingCondition & operator=(GameCore::Definition::BuildingCondition &&);
    // XP2 declaration 0x2287440
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22268b0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b3d40
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22b4270
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b150
    const char * GetTypeName() const;
    const char * GetBuildingType() const;
    // XP2 declaration 0x2a5d240
    uint32 GetBuildingTypeHash() const;
    // XP2 declaration 0x21ed6f0
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2a5d250
    bool IsUnlocksFromEffect() const;
    // XP2 declaration 0x22268c0
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x2287460
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x231b120
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
