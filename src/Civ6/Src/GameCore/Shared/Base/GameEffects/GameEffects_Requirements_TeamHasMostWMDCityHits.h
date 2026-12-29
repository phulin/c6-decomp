#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }

namespace GameEffects::Requirements {

using TeamListPtrVec = eastl::vector<const eastl::fixed_vector<GameCore::Player::Instance *, 64, true, eastl::allocator> *, eastl::allocator>;

} // namespace GameEffects::Requirements

namespace GameCore::Player { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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
