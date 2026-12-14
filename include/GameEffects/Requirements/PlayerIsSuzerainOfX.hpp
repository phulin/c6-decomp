#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Envoy.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2386de0
// Linux XP2 RVA 0x2386e50
class PlayerIsSuzerainOfX : public Simulation::Requirements::EnvoyRequirement {
public:
    // Linux XP2 RVA 0x2530d30
    PlayerIsSuzerainOfX(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::EnvoyQueries& envoys)
        : Simulation::Requirements::EnvoyRequirement(std::move(queries), envoys) {}
    // Linux XP2 RVA 0x2386cb0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_IS_SUZERAIN_OF_X"; }
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerGaveInfluenceToken(View, View);
private:
    Int m_eLeaderType{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
