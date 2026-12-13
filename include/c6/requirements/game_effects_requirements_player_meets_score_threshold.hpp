#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerMeetsScoreThreshold
namespace GameEffects::Requirements {
class PlayerMeetsScoreThreshold : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2533730
    PlayerMeetsScoreThreshold();
    // XP2 declaration 0x2387870
    // XP2 declaration 0x23878d0
    virtual ~PlayerMeetsScoreThreshold();  // virtual slot 0
    // XP2 declaration 0x2387680
    static const char * GetTypeName();
    // XP2 declaration 0x2387690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23876a0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x23878f0
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x2387a60
    void OnGameTurnIncremented();
    // XP2 declaration 0x2387a20
    int GetRequiredScoreThisDifficulty(GameCore::HandicapTypes eHandicap);
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;  // offset 0x88
    int m_iScoreLowestDifficulty;  // offset 0x98
    int m_iIncrementPerDifficulty;  // offset 0x9c
    int m_iExtraIncrementHighestDifficulty;  // offset 0xa0
};
}
#endif // XP2 scaffold
