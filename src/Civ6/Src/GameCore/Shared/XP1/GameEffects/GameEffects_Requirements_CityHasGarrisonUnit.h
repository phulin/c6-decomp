#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class CityHasGarrisonUnit final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::MilitaryFormationTypes m_MilitaryFormation;
    GameCore::Message::Handle m_OnUnitMovedEventHandle;
    GameCore::Unit::Instance * pMovedUnit;
public:
    // XP2 declaration 0x23b0e50
    // XP2 declaration 0x23b0eb0
    virtual ~CityHasGarrisonUnit();
    // XP2 declaration 0x23b0cd0
    static const char * GetTypeName();
    // XP2 declaration 0x23b0ce0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b0cf0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b0ed0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b1050
    void OnUnitMoved(GameCore::Unit::Instance * pUnit, const GameCore::PlotCoord & from, const GameCore::PlotCoord & to);
};

} // namespace GameEffects::Requirements
