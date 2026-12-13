#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSameSecretSociety
namespace GameEffects::Requirements {
class PlayerIsSameSecretSociety : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x25cae30
    PlayerIsSameSecretSociety();
    // XP2 declaration 0x23bfb60
    // XP2 declaration 0x23bfbe0
    virtual ~PlayerIsSameSecretSociety();  // virtual slot 0
    // XP2 declaration 0x23bfa30
    static const char * GetTypeName();
    // XP2 declaration 0x23bfa40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bfa50
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x23bfc00
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x23bfc80
    void OnSecretSocietyChanged(GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes eSecretSociety);
    GameCore::Message::Handle m_OnPlayerJoinedSecretSocietyHandle;  // offset 0x88
    GameCore::Message::Handle m_OnPlayerLeftSecretSocietyHandle;  // offset 0x98
};
}
#endif // XP2 scaffold
