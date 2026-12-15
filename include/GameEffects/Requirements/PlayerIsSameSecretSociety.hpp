#pragma once

#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerIsSameSecretSociety : public GameEffects::Requirements::SimpleRequirement {
public:
    PlayerIsSameSecretSociety();
    ~PlayerIsSameSecretSociety() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);

private:
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnSecretSocietyChanged(GameCore::PlayerTypes, GameCore::SecretSocietyTypes);

    GameCore::Message::Handle m_OnPlayerJoinedSecretSocietyHandle;  // 0x88
    GameCore::Message::Handle m_OnPlayerLeftSecretSocietyHandle;  // 0x98
};

} // namespace GameEffects::Requirements
