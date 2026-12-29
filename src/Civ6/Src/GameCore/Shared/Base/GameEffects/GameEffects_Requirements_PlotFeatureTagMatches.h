#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotRequirement.h"

namespace GameEffects::Requirements {

class PlotFeatureTagMatches final : public GameEffects::Requirements::PlotRequirement {
    GameCore::Message::Handle m_FeaturePlacedEventHandle;
    GameCore::Message::Handle m_FeatureRemovedEventHandle;
    std::string m_Tag;
public:
    // XP2 declaration 0x238ce70
    // XP2 declaration 0x238cf00
    virtual ~PlotFeatureTagMatches();
    // XP2 declaration 0x238cc50
    static const char * GetTypeName();
    // XP2 declaration 0x238cc60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238cc70
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x238cf20
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x238cf80
    void OnFeaturePlacedOrRemoved();
};

} // namespace GameEffects::Requirements
