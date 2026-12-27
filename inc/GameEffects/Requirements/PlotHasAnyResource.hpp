#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/PlotRequirement.hpp"

namespace GameEffects::Requirements {

class PlotHasAnyResource final : public GameEffects::Requirements::PlotRequirement {
    GameCore::Message::Handle m_PlotAnnexedHandle;
    GameCore::Message::Handle m_ResourceHarvestedHandle;
    GameCore::Message::Handle m_PlayerResourcesPlotVisibilityChangedHandle;
public:
    // XP2 declaration 0x23c7970
    // XP2 declaration 0x23c7a20
    virtual ~PlotHasAnyResource();
    // XP2 declaration 0x23c7530
    static const char * GetTypeName();
    // XP2 declaration 0x23c7540
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c7550
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c7a40
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x23c7ab0
    void OnResourceChanged(GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x23c7b00
    void OnResourceChangedConst(const GameCore::Map::Plot::Instance * plot);
};

} // namespace GameEffects::Requirements
