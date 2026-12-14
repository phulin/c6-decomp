#pragma once

#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerIsDifferentSecretSociety : public GameEffects::Requirements::SimpleRequirement {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bf2e0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    ~PlayerIsDifferentSecretSociety() override;
private:
    // XP2 declaration 0x23bf530
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23bf5b0
    void OnSecretSocietyChanged(GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes eSecretSociety);
public:
    // XP2 declaration 0x25c95e0
    PlayerIsDifferentSecretSociety();
private:
    GameCore::Message::Handle m_OnPlayerDiscoveredSecretSocietyHandle;  // 0x88
    GameCore::Message::Handle m_OnPlayerJoinedSecretSocietyHandle;  // 0x98
    GameCore::Message::Handle m_OnPlayerLeftSecretSocietyHandle;  // 0xa8
};

} // namespace GameEffects::Requirements
