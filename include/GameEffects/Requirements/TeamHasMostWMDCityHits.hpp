#pragma once

#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class TeamHasMostWMDCityHits : public SimpleRequirement {
public:
    TeamHasMostWMDCityHits();
    ~TeamHasMostWMDCityHits() override;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo& info);
    // XP2 declaration 0x2395270
    void PushTextArguments(LocalizedString& str) const override;
protected:
    bool CheckWMDHitCount(int& subjectHits, eastl::vector<const GameCore::Player::List*, eastl::allocator>& tiedTeams) const;
    bool OnInitialize(const RequirementParameters& parameters) override;
    RequirementState Test() override;
    unsigned int CountTeamScore(const GameCore::Player::List* teamMembers) const;
    GameCore::PlayerTypes FindLowestPlayerID(const GameCore::Player::List* teamMembers) const;
    unsigned int CountTeamWMDHits(const GameCore::Player::List* teamMembers) const;
    void OnGameTurnStarted();
    void OnWMDDirectCityHitsChanged(const GameCore::Player::Instance* player);

private:
    GameEffects::ArgumentNumeric m_minHitsRequired;  // 0x88
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;  // 0x90
    GameCore::Message::Handle m_OnWMDDirectCityHitsChangedEventHandle;  // 0xa0
};

} // namespace GameEffects::Requirements
