#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class PlayerDominationVictory : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x25bed80
    PlayerDominationVictory() = default;
    // Linux XP2 RVA 0x23ba680
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_DOMINATION_VICTORY"; }
private:
    std::int32_t m_PlayerId{};
    Unsubscribe m_OnCityBuiltEventHandle{};
    Unsubscribe m_OnCityDestroyedEventHandle{};
    Unsubscribe m_OnCityRazedEventHandle{};
    Unsubscribe m_OnPlayerRemovedEventHandle{};

public:
    // XP2 declaration 0x23ba690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ba6a0
    bool GetProgress(int & current, int & total) const;
    // XP2 declaration 0x23ba8a0
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23bab40
    // XP2 declaration 0x23bac10
    void Destruct();
    // XP2 declaration 0x23bac30
    GameEffects::RequirementState Test();
    // XP2 declaration 0x23bae60
    void OnCityBuiltOrDestroyed(GameCore::City::Instance * city);
    // XP2 declaration 0x23baeb0
    void OnCityRazed(GameCore::PlayerTypes ePrevOwner, GameCore::City::Instance * city);
    // XP2 declaration 0x23baed0
    void OnPlayerRemoved(GameCore::Player::Instance * player);
};

} // namespace c6::requirements
