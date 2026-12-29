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

class PlotFeatureTypeMatches final : public GameEffects::Requirements::PlotRequirement {
    GameCore::Message::Handle m_FeaturePlacedEventHandle;
    GameCore::Message::Handle m_FeatureRemovedEventHandle;
    GameCore::FeatureTypes m_eFeatureType;
    bool m_CanBeAdded;
public:
    // XP2 declaration 0x238d190
    // XP2 declaration 0x238d210
    virtual ~PlotFeatureTypeMatches();
    // XP2 declaration 0x238cf90
    static const char * GetTypeName();
    // XP2 declaration 0x238cfa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238cfe0
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x238d230
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x238d260
    void OnFeaturePlacedOrRemoved(GameCore::FeatureTypes feature);
};

} // namespace GameEffects::Requirements
