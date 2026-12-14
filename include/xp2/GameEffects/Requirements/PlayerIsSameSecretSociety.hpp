#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsSameSecretSociety : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23bfa30
    static const char * GetTypeName();
    // XP2 declaration 0x23bfa40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bfa50
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x23bfb60
    // XP2 declaration 0x23bfbe0
    virtual ~PlayerIsSameSecretSociety();
private:
    // XP2 declaration 0x23bfc00
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23bfc80
    void OnSecretSocietyChanged(GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes eSecretSociety);
public:
    // XP2 declaration 0x25cae30
    PlayerIsSameSecretSociety();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerJoinedSecretSocietyHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerLeftSecretSocietyHandle;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
