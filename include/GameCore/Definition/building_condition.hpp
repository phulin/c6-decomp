#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class BuildingCondition : public IProperties {
public:
    bool m_UnlocksFromEffect{};

    // Linux XP2 RVA 0x2a5d250
    [[nodiscard]] bool IsUnlocksFromEffect() const { return m_UnlocksFromEffect; }

    std::uint32_t m_BuildingTypeHash{};

    // Linux XP2 RVA 0x2a5d240
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }

public:
    // XP2 declaration 0x21ed6f0
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2226870
    static void Construct();
    // XP2 declaration 0x22268b0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22268c0
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    // XP2 declaration 0x22793b0
    // XP2 declaration 0x22793e0
    void Destruct();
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
};
}
