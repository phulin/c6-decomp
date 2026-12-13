#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsDifferentSecretSociety
namespace GameEffects::Requirements {
class PlayerIsDifferentSecretSociety : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x25c95e0
    PlayerIsDifferentSecretSociety();
    // XP2 declaration 0x23bf460
    // XP2 declaration 0x23bf510
    virtual ~PlayerIsDifferentSecretSociety();  // virtual slot 0
    // XP2 declaration 0x23bf2c0
    static const char * GetTypeName();
    // XP2 declaration 0x23bf2d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bf2e0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x23bf530
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x23bf5b0
    void OnSecretSocietyChanged(GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes eSecretSociety);
    GameCore::Message::Handle m_OnPlayerDiscoveredSecretSocietyHandle;  // offset 0x88
    GameCore::Message::Handle m_OnPlayerJoinedSecretSocietyHandle;  // offset 0x98
    GameCore::Message::Handle m_OnPlayerLeftSecretSocietyHandle;  // offset 0xa8
};
}
#endif // XP2 scaffold
