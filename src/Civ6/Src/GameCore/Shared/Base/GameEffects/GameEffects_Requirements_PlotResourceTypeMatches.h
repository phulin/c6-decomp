#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotRequirement.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameEffects::Requirements {

class PlotResourceTypeMatches final : public GameEffects::Requirements::PlotRequirement {
    ::Types::Vector<GameCore::ResourceTypes, ::Types::LinearAlloc::Default<1, 0> > m_Resources;
    GameCore::Message::Handle m_ResourceHarvestedHandle;
public:
    // XP2 declaration 0x238f820
    // XP2 declaration 0x238f890
    virtual ~PlotResourceTypeMatches();
    // XP2 declaration 0x238f800
    static const char * GetTypeName();
    // XP2 declaration 0x238f810
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238f8b0
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x238fb30
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x238fba0
    void OnResourceChangedConst(const GameCore::Map::Plot::Instance * plot);
};

} // namespace GameEffects::Requirements
