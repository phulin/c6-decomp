#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class CityHasNationalPark final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnNationalParkBuiltHandle;
public:
    // XP2 declaration 0x2376660
    // XP2 declaration 0x23766c0
    virtual ~CityHasNationalPark();
    // XP2 declaration 0x2376590
    static const char * GetTypeName();
    // XP2 declaration 0x23765a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23765b0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23766e0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2376730
    void OnNationalParkBuilt(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord kLocation);
};

} // namespace GameEffects::Requirements
