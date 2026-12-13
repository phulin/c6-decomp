#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasMostWMDCityHits
namespace GameEffects::Requirements {
class PlayerHasMostWMDCityHits : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2528260
    PlayerHasMostWMDCityHits();
    // XP2 declaration 0x23849e0
    // XP2 declaration 0x2384a60
    virtual ~PlayerHasMostWMDCityHits();  // virtual slot 0
    // XP2 declaration 0x23844e0
    static const char * GetTypeName();
    // XP2 declaration 0x23844f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2384500
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 21
private:
    // XP2 declaration 0x2384820
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x2384a80
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x2384c60
    void OnGameTurnStarted();
    // XP2 declaration 0x2384c70
    void OnWMDDirectCityHitsChanged(const GameCore::Player::Instance * player);
    // XP2 declaration 0x23846e0
    bool CheckWMDHitCount(int & subjectHits, GameEffects::Requirements::PlayerInstancePtrVec & tiedPlayers) const;
    GameEffects::ArgumentNumeric m_minHitsRequired;  // offset 0x88
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;  // offset 0x90
    GameCore::Message::Handle m_OnWMDDirectCityHitsChangedEventHandle;  // offset 0xa0
};
}
#endif // XP2 scaffold
