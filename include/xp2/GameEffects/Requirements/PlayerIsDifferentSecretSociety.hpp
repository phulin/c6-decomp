#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsDifferentSecretSociety : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23bf2c0
    static const char * GetTypeName();
    // XP2 declaration 0x23bf2d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bf2e0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x23bf460
    // XP2 declaration 0x23bf510
    virtual ~PlayerIsDifferentSecretSociety();
private:
    // XP2 declaration 0x23bf530
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23bf5b0
    void OnSecretSocietyChanged(GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes eSecretSociety);
public:
    // XP2 declaration 0x25c95e0
    PlayerIsDifferentSecretSociety();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerDiscoveredSecretSocietyHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerJoinedSecretSocietyHandle;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerLeftSecretSocietyHandle;  // 0xa8
};

} // namespace xp2::GameEffects::Requirements
