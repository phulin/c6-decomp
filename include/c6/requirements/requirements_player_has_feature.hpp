#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class PlayerHasFeature : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2524050
    PlayerHasFeature() = default;
    // Linux XP2 RVA 0x2381a30
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_FEATURE"; }
private:
    Unsubscribe m_OnFeaturePlacedHandle{};
    Unsubscribe m_OnFeatureRemovedHandle{};
    Unsubscribe m_OnPlotAnnexedHandle{};
    std::int32_t m_PlayerId{};
    std::int32_t m_Feature{};
};

} // namespace c6::requirements
