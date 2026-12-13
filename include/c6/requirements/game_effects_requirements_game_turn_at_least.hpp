#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameTurnAtLeast
namespace GameEffects::Requirements {
class GameTurnAtLeast : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x250fdd0
    GameTurnAtLeast();
    // XP2 declaration 0x237a680
    // XP2 declaration 0x237a6e0
    virtual ~GameTurnAtLeast();  // virtual slot 0
    // XP2 declaration 0x237a3c0
    static const char * GetTypeName();
    // XP2 declaration 0x237a3d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237a3e0
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 21
private:
    // XP2 declaration 0x237a500
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x237a700
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x237a710
    void OnGameTurnIncremented();
    // XP2 declaration 0x237a4a0
    bool IsTurnAtLeast() const;
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;  // offset 0x88
    int m_MinGameTurn;  // offset 0x98
    bool m_AdjustForGameSpeed;  // offset 0x9c
};
}
#endif // XP2 scaffold
