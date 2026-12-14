#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/envoy.hpp"

namespace c6::requirements {

class PlayerIsSuzerainOfX : public EnvoyRequirement {
public:
    // Linux XP2 RVA 0x2530d30
    PlayerIsSuzerainOfX(PlayerQueries queries, EnvoyQueries& envoys)
        : EnvoyRequirement(std::move(queries), envoys) {}
    // Linux XP2 RVA 0x2386cb0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_IS_SUZERAIN_OF_X"; }
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerGaveInfluenceToken(View, View);
private:
    Int m_eLeaderType{};

public:
    // XP2 declaration 0x2386cc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2386de0
    // XP2 declaration 0x2386e50
    void Destruct();
};

} // namespace c6::requirements
