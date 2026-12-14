#pragma once

#include "GameCore/Message/Handle.hpp"
#include "xp2/types.hpp"
#include "c6/requirements/requirements.hpp"

namespace GameEffects::Requirements {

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
    GameCore::Message::Handle m_OnPlayerJoinedSecretSocietyHandle;  // 0x88
    GameCore::Message::Handle m_OnPlayerLeftSecretSocietyHandle;  // 0x98
};

} // namespace GameEffects::Requirements
