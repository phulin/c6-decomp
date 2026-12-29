#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotRequirement.h"

namespace GameEffects::Requirements {

class PlotResourceClassTypeMatches final : public GameEffects::Requirements::PlotRequirement {
    std::string m_ResourceClassType;
    GameCore::Message::Handle m_ResourceHarvestedHandle;
public:
    // XP2 declaration 0x238f520
    // XP2 declaration 0x238f590
    virtual ~PlotResourceClassTypeMatches();
    // XP2 declaration 0x238f240
    static const char * GetTypeName();
    // XP2 declaration 0x238f250
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238f260
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x238f5b0
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x238f630
    void OnResourceChangedConst(const GameCore::Map::Plot::Instance * plot);
};

} // namespace GameEffects::Requirements
