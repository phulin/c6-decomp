#pragma once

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
};

} // namespace c6::requirements
