#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class BuildingCondition : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21ed6f0
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2226870
    BuildingCondition();
    // XP2 declaration 0x22268b0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22268c0
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    // XP2 declaration 0x22793b0
    // XP2 declaration 0x22793e0
    virtual ~BuildingCondition();
    // XP2 declaration 0x2287440
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2287460
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x22b3d40
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22b4270
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231b120
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b150
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_BuildingTypeHash;  // 0x18
    String::Basic m_BuildingType;  // 0x20
    bool m_UnlocksFromEffect;  // 0x28
    const GameCore::Definition::Building * m_BuildingReference;  // 0x30
};

} // namespace xp2::GameCore::Definition
