#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamHasMostWMDCityHits
namespace GameEffects::Requirements {
class TeamHasMostWMDCityHits : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2554450
    TeamHasMostWMDCityHits();
    // XP2 declaration 0x2395780
    // XP2 declaration 0x2395800
    virtual ~TeamHasMostWMDCityHits();  // virtual slot 0
    // XP2 declaration 0x2395250
    static const char * GetTypeName();
    // XP2 declaration 0x2395260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2395270
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 21
protected:
    // XP2 declaration 0x23955c0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x2395820
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x2395b70
    void OnGameTurnStarted();
    // XP2 declaration 0x2395b80
    void OnWMDDirectCityHitsChanged(const GameCore::Player::Instance * player);
    // XP2 declaration 0x2395430
    bool CheckWMDHitCount(int & subjectHits, GameEffects::Requirements::TeamListPtrVec & tiedPlayers) const;
    // XP2 declaration 0x2395af0
    uint CountTeamWMDHits(const GameCore::Player::List * teamMembers) const;
    // XP2 declaration 0x23959f0
    uint CountTeamScore(const GameCore::Player::List * teamMembers) const;
    // XP2 declaration 0x2395a70
    GameCore::PlayerTypes FindLowestPlayerID(const GameCore::Player::List * teamMembers) const;
    GameEffects::ArgumentNumeric m_minHitsRequired;  // offset 0x88
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;  // offset 0x90
    GameCore::Message::Handle m_OnWMDDirectCityHitsChangedEventHandle;  // offset 0xa0
};
}
#endif // XP2 scaffold
