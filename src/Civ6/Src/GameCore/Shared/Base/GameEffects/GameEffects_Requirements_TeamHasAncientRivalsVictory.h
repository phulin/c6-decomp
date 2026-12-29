#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class TeamHasAncientRivalsVictory final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;
public:
    // XP2 declaration 0x2392d40
    // XP2 declaration 0x2392da0
    virtual ~TeamHasAncientRivalsVictory();
    // XP2 declaration 0x23922a0
    static const char * GetTypeName();
    // XP2 declaration 0x23922b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23922c0
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    // XP2 declaration 0x2392c90
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2392dc0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23932a0
    void OnGameTurnStarted();
    void OnUnitCreatedOrDestroyed(GameCore::Unit::Instance *);
    // XP2 declaration 0x23928b0
    static int GetNumRevealedHexes(GameCore::Player::Instance * p);
    // XP2 declaration 0x23928c0
    static int GetNumTilesPillaged(const GameCore::Player::Instance * p);
    // XP2 declaration 0x23928d0
    static int GetNumCivicsCompleted(const GameCore::Player::Instance * p);
    // XP2 declaration 0x23928f0
    static int GetNumWonders(const GameCore::Player::Instance * p);
    // XP2 declaration 0x2393200
    static int GetScore(const GameCore::Player::Instance * p);
    // XP2 declaration 0x2393290
    static int GetPlayerID(const GameCore::Player::Instance * p);
};

} // namespace GameEffects::Requirements
