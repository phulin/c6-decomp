#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class PlayerEnvironment : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x251a5c0
    PlayerEnvironment() = default;
    // Linux XP2 RVA 0x237db20
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_ENVIRONMENT"; }
private:
    std::int32_t m_iPlotFeatureRemovedValue{};
    std::int32_t m_iNationalParkConstructedValue{};
    std::int32_t m_iForestPlacedValue{};
    std::int32_t m_iOveralExploitationScoreThreshold{};
    bool m_bBelowThreshold{};
    Unsubscribe m_OnTurnStartedHandle{};

public:
    // XP2 declaration 0x237db30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237db40
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237ddb0
    // XP2 declaration 0x237de10
    void Destruct();
    // XP2 declaration 0x237de30
    GameEffects::RequirementState Test();
    // XP2 declaration 0x237df40
    void OnTurnStarted(const GameEffects::PlayerReference player);
};

} // namespace c6::requirements
