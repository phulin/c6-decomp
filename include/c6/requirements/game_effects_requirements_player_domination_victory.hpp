#pragma once

#include "c6/requirements.hpp"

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
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerDominationVictory
namespace GameEffects::Requirements {
class PlayerDominationVictory : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23bab40
    // XP2 declaration 0x23bac10
    virtual ~PlayerDominationVictory();  // virtual slot 0
    // XP2 declaration 0x23ba690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ba6a0
    virtual bool GetProgress(int & current, int & total) const;  // virtual slot 11
private:
    // XP2 declaration 0x23ba8a0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x23bac30
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x23bae60
    void OnCityBuiltOrDestroyed(GameCore::City::Instance * city);
    // XP2 declaration 0x23baeb0
    void OnCityRazed(GameCore::PlayerTypes ePrevOwner, GameCore::City::Instance * city);
    // XP2 declaration 0x23baed0
    void OnPlayerRemoved(GameCore::Player::Instance * player);
    GameCore::PlayerTypes m_PlayerId;  // offset 0x88
    GameCore::Message::Handle m_OnCityBuiltEventHandle;  // offset 0x90
    GameCore::Message::Handle m_OnCityDestroyedEventHandle;  // offset 0xa0
    GameCore::Message::Handle m_OnCityRazedEventHandle;  // offset 0xb0
    GameCore::Message::Handle m_OnPlayerRemovedEventHandle;  // offset 0xc0
};
}
#endif // XP2 scaffold
