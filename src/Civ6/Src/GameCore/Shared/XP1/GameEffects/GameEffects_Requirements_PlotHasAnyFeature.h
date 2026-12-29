#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotRequirement.h"

namespace GameEffects::Requirements {

class PlotHasAnyFeature final : public GameEffects::Requirements::PlotRequirement {
    GameCore::Message::Handle m_FeaturePlacedHandle;
    GameCore::Message::Handle m_FeatureRemovedHandle;
public:
    // XP2 declaration 0x23c7410
    // XP2 declaration 0x23c7490
    virtual ~PlotHasAnyFeature();
    // XP2 declaration 0x23c70f0
    static const char * GetTypeName();
    // XP2 declaration 0x23c7100
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c7110
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c74b0
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x23c74e0
    void OnFeatureChanged(const GameCore::Map::Plot::Instance * plot, GameCore::FeatureTypes feature);
};

} // namespace GameEffects::Requirements
