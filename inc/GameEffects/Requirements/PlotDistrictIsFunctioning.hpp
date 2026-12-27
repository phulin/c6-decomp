#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/DistrictReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/PlotRequirement.hpp"

namespace GameEffects::Requirements {

class PlotDistrictIsFunctioning final : public GameEffects::Requirements::PlotRequirement {
    GameCore::Message::Handle m_DistrictBuiltEventHandle;
    GameCore::Message::Handle m_DistrictDestroyedEventHandle;
    GameCore::Message::Handle m_DistrictPillagedEventHandle;
    GameCore::Message::Handle m_DistrictRepairedEventHandle;
public:
    // XP2 declaration 0x23c5ed0
    // XP2 declaration 0x23c5fa0
    virtual ~PlotDistrictIsFunctioning();
    // XP2 declaration 0x23c5c90
    static const char * GetTypeName();
    // XP2 declaration 0x23c5ca0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c5cc0
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c5fc0
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x23c6030
    void OnDistrictUpdated(const GameEffects::DistrictReference & district);
};

} // namespace GameEffects::Requirements
