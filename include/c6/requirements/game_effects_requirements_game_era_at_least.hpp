#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameEraAtLeast
namespace GameEffects::Requirements {
class GameEraAtLeast : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x250ebd0
    GameEraAtLeast();
    // XP2 declaration 0x237a240
    // XP2 declaration 0x237a2a0
    virtual ~GameEraAtLeast();  // virtual slot 0
    // XP2 declaration 0x2379ff0
    static const char * GetTypeName();
    // XP2 declaration 0x237a000
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237a010
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 21
private:
    // XP2 declaration 0x237a100
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x237a2c0
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x237a2d0
    void OnPlayerChangeEra(GameCore::PlayerTypes playerID, GameCore::EraTypes eOldEra, GameCore::EraTypes eEra);
    // XP2 declaration 0x237a050
    bool IsEraReached() const;
    GameCore::Message::Handle m_OnPlayerChangeEraEventHandle;  // offset 0x88
    GameCore::EraTypes m_eraDefIndex;  // offset 0x98
    int m_minGameEraChronIndex;  // offset 0x9c
};
}
#endif // XP2 scaffold
