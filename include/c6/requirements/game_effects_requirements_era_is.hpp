#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::EraIs
namespace GameEffects::Requirements {
class EraIs : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x250cb80
    EraIs();
    // XP2 declaration 0x2379850
    // XP2 declaration 0x23798c0
    virtual ~EraIs();  // virtual slot 0
    // XP2 declaration 0x23796f0
    static const char * GetTypeName();
    // XP2 declaration 0x2379700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2379710
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x23798e0
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x2379930
    void OnPlayerChangeEra(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eOldEra, GameCore::EraTypes eEra);
    // XP2 declaration 0x2379980
    void OnGameEraChanged(GameCore::EraTypes eOldEra, GameCore::EraTypes eEra);
    GameCore::Message::Handle m_OnGameEraChangedEventHandle;  // offset 0x88
    GameCore::Message::Handle m_OnPlayerChangedEraHandle;  // offset 0x98
    GameCore::EraTypes m_EraType;  // offset 0xa8
    int m_EraChronologyIndex;  // offset 0xac
};
}
#endif // XP2 scaffold
