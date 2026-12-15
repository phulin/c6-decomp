#pragma once

#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerIsDifferentSecretSociety : public GameEffects::Requirements::SimpleRequirement {
public:
    PlayerIsDifferentSecretSociety();
    ~PlayerIsDifferentSecretSociety() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);

private:
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnSecretSocietyChanged(GameCore::PlayerTypes, GameCore::SecretSocietyTypes);

    GameCore::Message::Handle m_OnPlayerDiscoveredSecretSocietyHandle;  // 0x88
    GameCore::Message::Handle m_OnPlayerJoinedSecretSocietyHandle;  // 0x98
    GameCore::Message::Handle m_OnPlayerLeftSecretSocietyHandle;  // 0xa8
};

} // namespace GameEffects::Requirements
