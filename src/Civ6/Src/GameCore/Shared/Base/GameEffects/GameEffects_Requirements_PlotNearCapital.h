#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotRequirement.h"

namespace GameEffects::Requirements {

class PlotNearCapital final : public GameEffects::Requirements::PlotRequirement {
    int m_iMinDistance;
    int m_iMaxDistance;
    GameCore::Message::Handle m_PlayerCapitalChanged;
public:
    // XP2 declaration 0x238e930
    // XP2 declaration 0x238e990
    virtual ~PlotNearCapital();
    // XP2 declaration 0x238e880
    static const char * GetTypeName();
    // XP2 declaration 0x238e890
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238e9b0
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x238eb90
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x238ec40
    void OnCapitalCityChanged(const GameCore::City::Instance * city);
};

} // namespace GameEffects::Requirements
