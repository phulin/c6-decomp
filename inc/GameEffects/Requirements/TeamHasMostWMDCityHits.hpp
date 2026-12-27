#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/Player/List.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/ArgumentNumeric.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameEffects/Requirements/TeamListPtrVec.hpp"
#include "uint.hpp"

namespace GameEffects::Requirements {

class TeamHasMostWMDCityHits final : public GameEffects::Requirements::SimpleRequirement {
protected:
    GameEffects::ArgumentNumeric m_minHitsRequired;
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;
    GameCore::Message::Handle m_OnWMDDirectCityHitsChangedEventHandle;
public:
    // XP2 declaration 0x2395780
    // XP2 declaration 0x2395800
    virtual ~TeamHasMostWMDCityHits();
    // XP2 declaration 0x2395250
    static const char * GetTypeName();
    // XP2 declaration 0x2395260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2395270
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
protected:
    // XP2 declaration 0x23955c0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2395820
    virtual GameEffects::RequirementState Test();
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
};

} // namespace GameEffects::Requirements
