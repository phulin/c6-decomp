#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::AllianceSharesSecretSociety
namespace GameEffects::Requirements {
class AllianceSharesSecretSociety : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x25a5810
    AllianceSharesSecretSociety();
    // XP2 declaration 0x23aff70
    // XP2 declaration 0x23afff0
    virtual ~AllianceSharesSecretSociety();  // virtual slot 0
    // XP2 declaration 0x23afda0
    static const char * GetTypeName();
    // XP2 declaration 0x23afdb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23afdc0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x23afed0
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x23aff20
    void OnSecretSocietyChanged(GameCore::PlayerTypes player, GameCore::SecretSocietyTypes eSecretSociety);
    GameCore::Message::Handle m_OnSecretSocietyJoinedHandle;  // offset 0x88
    GameCore::Message::Handle m_OnSecretSocietyLeftHandle;  // offset 0x98
};
}
#endif // XP2 scaffold
