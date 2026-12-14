#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class BuildingCondition : public IProperties {
public:
    std::string m_BuildingType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Building* m_BuildingReference{};

    // Linux XP2 RVA 0x2287440
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22268b0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22b3d40
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22b4270
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x22268c0
    void SetIsUnlocksFromEffect(bool unlocksFromEffect) { m_UnlocksFromEffect = unlocksFromEffect; }
    // Linux XP2 RVA 0x2287460
    void SetBuildingReference(const Building* buildingReference) { m_BuildingReference = buildingReference; }

    bool m_UnlocksFromEffect{};

    // Linux XP2 RVA 0x2a5d250
    [[nodiscard]] bool IsUnlocksFromEffect() const { return m_UnlocksFromEffect; }

    std::uint32_t m_BuildingTypeHash{};

    // Linux XP2 RVA 0x2a5d240
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }

    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2226870
    static void Construct();
    // XP2 declaration 0x22793b0
    // XP2 declaration 0x22793e0
    void Destruct();
    // XP2 declaration 0x231b120
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
