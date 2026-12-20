#pragma once

#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerHasMostWMDCityHits : public SimpleRequirement {
public:
    PlayerHasMostWMDCityHits();
    ~PlayerHasMostWMDCityHits() override;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo& info);
    // XP2 declaration 0x2384500
    void PushTextArguments(LocalizedString& str) const override;
private:
    bool CheckWMDHitCount(int& subjectHits, PlayerInstancePtrVec& tiedPlayers) const;
    bool OnInitialize(const RequirementParameters& parameters) override;
    RequirementState Test() override;
    void OnGameTurnStarted();
    void OnWMDDirectCityHitsChanged(const GameCore::Player::Instance* player);

    GameEffects::ArgumentNumeric m_minHitsRequired;  // 0x88
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;  // 0x90
    GameCore::Message::Handle m_OnWMDDirectCityHitsChangedEventHandle;  // 0xa0
};

} // namespace GameEffects::Requirements
