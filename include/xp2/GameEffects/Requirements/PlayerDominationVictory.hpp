#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerDominationVictory : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23ba690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ba6a0
    virtual bool GetProgress(int & current, int & total) const;
private:
    // XP2 declaration 0x23ba8a0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x23bab40
    // XP2 declaration 0x23bac10
    virtual ~PlayerDominationVictory();
private:
    // XP2 declaration 0x23bac30
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23bae60
    void OnCityBuiltOrDestroyed(GameCore::City::Instance * city);
    // XP2 declaration 0x23baeb0
    void OnCityRazed(GameCore::PlayerTypes ePrevOwner, GameCore::City::Instance * city);
    // XP2 declaration 0x23baed0
    void OnPlayerRemoved(GameCore::Player::Instance * player);
    GameCore::PlayerTypes m_PlayerId;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnCityBuiltEventHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnCityDestroyedEventHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnCityRazedEventHandle;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerRemovedEventHandle;  // 0xc0
};

} // namespace xp2::GameEffects::Requirements
