#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_Victory_Helpers.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameEffects::Requirements {

class TeamHasMostPromotionClass final : public GameEffects::Requirements::SimpleRequirement {
protected:
    GameEffects::ArgumentString m_promotionClass;
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;
    GameCore::Message::Handle m_OnUnitCreatedEventHandle;
    GameCore::Message::Handle m_OnUnitDestroyedEventHandle;
    GameCore::TeamTypes m_team;
public:
    // XP2 declaration 0x23941c0
    // XP2 declaration 0x2394290
    virtual ~TeamHasMostPromotionClass();
    // XP2 declaration 0x2393b70
    static const char * GetTypeName();
    // XP2 declaration 0x2393b80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2393b90
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
protected:
    // XP2 declaration 0x2393ec0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23942b0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2394600
    void OnGameTurnStarted();
    // XP2 declaration 0x2394610
    void OnUnitCreatedOrDestroyed(GameCore::Unit::Instance * unit);
    // XP2 declaration 0x2393d50
    bool CheckUnitCount(int & subjectCount, GameEffects::Requirements::Victory::TeamListPtrVec & tiedTeams) const;
    // XP2 declaration 0x2394580
    uint CountPromotionClass(const GameCore::Player::List * teamMembers) const;
    // XP2 declaration 0x2394480
    uint CountTeamScore(const GameCore::Player::List * teamMembers) const;
    // XP2 declaration 0x2394500
    GameCore::PlayerTypes FindLowestPlayerID(const GameCore::Player::List * teamMembers) const;
};

} // namespace GameEffects::Requirements
