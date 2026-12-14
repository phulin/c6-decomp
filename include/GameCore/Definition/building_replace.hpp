#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class BuildingReplace : public IProperties {
public:
    const Building* m_BaseBuildingReference{};
    const Building* m_ReplacementBuildingReference{};

    // Linux XP2 RVA 0x26ac200
    [[nodiscard]] const Building* GetBaseBuildingReference() const { return m_BaseBuildingReference; }
    // Linux XP2 RVA 0x26ac1e0
    [[nodiscard]] const Building* GetReplacementBuildingReference() const { return m_ReplacementBuildingReference; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CivUniqueBuildingTypeHash{};

    // Linux XP2 RVA 0x2939400
    [[nodiscard]] std::uint32_t GetCivUniqueBuildingTypeHash() const { return m_CivUniqueBuildingTypeHash; }
    // Linux XP2 RVA 0x2a5be20
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

};
}
