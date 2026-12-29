#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class CityID; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class AllianceCityHasRouteBetweenAllies final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnRouteStarted;
    GameCore::Message::Handle m_OnRouteEnded;
public:
    // XP2 declaration 0x23afb30
    // XP2 declaration 0x23afbb0
    virtual ~AllianceCityHasRouteBetweenAllies();
    // XP2 declaration 0x23af9d0
    static const char * GetTypeName();
    // XP2 declaration 0x23af9e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23af9f0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23afbd0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23afcd0
    void OnRouteChanged(GameCore::Player::CityID citya, GameCore::PlayerTypes receivingPlayer);
};

} // namespace GameEffects::Requirements
