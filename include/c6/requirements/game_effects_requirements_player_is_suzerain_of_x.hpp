#pragma once

#include "c6/envoy_requirements.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSuzerainOfX
namespace GameEffects::Requirements {
class PlayerIsSuzerainOfX : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2386de0
    // XP2 declaration 0x2386e50
    virtual ~PlayerIsSuzerainOfX();  // virtual slot 0
    // XP2 declaration 0x2386cc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    GameCore::Message::Handle m_OnPlayerGaveInfluenceTokenEventHandle;  // offset 0x88
    GameCore::Message::Handle m_OnPlayerTurnStartHandle;  // offset 0x98
    GameCore::LeaderTypes m_eLeaderType;  // offset 0xa8
};
}
#endif // XP2 scaffold
