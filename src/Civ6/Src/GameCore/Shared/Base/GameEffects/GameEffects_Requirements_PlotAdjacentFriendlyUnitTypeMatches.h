#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlotAdjacentFriendlyUnitTypeMatches final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::UnitTypes m_eUnitType;
    bool m_bIncludeCenter;
    GameCore::Message::Handle m_OnUnitMovedEventHandle;
public:
    // XP2 declaration 0x238b030
    // XP2 declaration 0x238b090
    virtual ~PlotAdjacentFriendlyUnitTypeMatches();
    // XP2 declaration 0x238ae10
    static const char * GetTypeName();
    // XP2 declaration 0x238ae20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238aec0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x238b0b0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x238b3a0
    void OnUnitMoved(GameCore::Unit::Instance * pUnit, const GameCore::PlotCoord & from, const GameCore::PlotCoord & to);
    // XP2 declaration 0x238b300
    bool TestUnit(GameCore::PlayerTypes eThisPlayer, const GameCore::Unit::Instance * pUnit) const;
    // XP2 declaration 0x238b540
    bool IsFriendlyUnit(GameCore::PlayerTypes eThisPlayer, const GameCore::Player::Instance & otherPlayer) const;
};

} // namespace GameEffects::Requirements
