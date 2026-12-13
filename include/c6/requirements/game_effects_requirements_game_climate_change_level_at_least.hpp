#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameClimateLevelAtLeast
namespace GameEffects::Requirements {
class GameClimateLevelAtLeast : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x262e490
    GameClimateLevelAtLeast();
    // XP2 declaration 0x23f2680
    // XP2 declaration 0x23f26e0
    virtual ~GameClimateLevelAtLeast();  // virtual slot 0
    // XP2 declaration 0x23f2520
    static const char * GetTypeName();
    // XP2 declaration 0x23f2530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23f2540
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x23f2700
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x23f2730
    void OnTurnStarted();
    GameCore::Message::Handle m_OnGameTurnStarted;  // offset 0x88
    int m_iClimateLevel;  // offset 0x98
};
}
#endif // XP2 scaffold
