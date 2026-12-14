#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x2381a40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2381a50
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2381cd0
    // XP2 declaration 0x2381d80
    void Destruct();
    // XP2 declaration 0x2381da0
    GameEffects::RequirementState Test();
    // XP2 declaration 0x2381f40
    void OnFeatureChanged(GameCore::Map::Plot::Instance * plot, GameCore::FeatureTypes Feature);
};

} // namespace c6::requirements
