#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Unit_RockbandResult_XP2 : public IProperties {
public:
    bool m_ExtraPromotion{};
    bool m_GainsLevel{};
    bool m_Dies{};

    // Linux XP2 RVA 0x2bf3d40
    [[nodiscard]] bool IsDies() const { return m_Dies; }
    // Linux XP2 RVA 0x2bf3c90
    [[nodiscard]] bool IsExtraPromotion() const { return m_ExtraPromotion; }
    // Linux XP2 RVA 0x2bf3ca0
    [[nodiscard]] bool IsGainsLevel() const { return m_GainsLevel; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ResultTypeHash{};
    std::int32_t m_AlbumSales{};
    std::int32_t m_BaseProbability{};
    std::int32_t m_TourismBomb{};

    // Linux XP2 RVA 0x2bf3c70
    [[nodiscard]] std::int32_t GetAlbumSales() const { return m_AlbumSales; }
    // Linux XP2 RVA 0x2bf3d70
    [[nodiscard]] std::int32_t GetBaseProbability() const { return m_BaseProbability; }
    // Linux XP2 RVA 0x295e1e0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2dca8e0
    [[nodiscard]] std::int32_t GetTourismBomb() const { return m_TourismBomb; }
    // Linux XP2 RVA 0x2311240
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ResultTypeHash; }

};
}
