#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/DistrictReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/AdjacentPlotRequirement.hpp"

namespace GameEffects::Requirements {

class PlotAdjacentDistrictTypeMatches final : public GameEffects::Requirements::AdjacentPlotRequirement {
    GameCore::DistrictTypes m_eDistrictType;
    GameCore::Message::Handle m_DistrictBuiltEventHandle;
    GameCore::Message::Handle m_DistrictDestroyedEventHandle;
public:
    // XP2 declaration 0x23c4910
    // XP2 declaration 0x23c4990
    virtual ~PlotAdjacentDistrictTypeMatches();
    // XP2 declaration 0x23c4760
    static const char * GetTypeName();
    // XP2 declaration 0x23c4770
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c4780
    virtual bool AdjacentPlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c49b0
    virtual GameEffects::RequirementState TestAdjacentPlot(const GameCore::Map::Plot::Instance * basePlot, const GameCore::Map::Plot::Instance * adjacentPlot);
    // XP2 declaration 0x23c4a30
    void OnDistrictBuiltOrDestroyed(const GameEffects::DistrictReference & district);
};

} // namespace GameEffects::Requirements
