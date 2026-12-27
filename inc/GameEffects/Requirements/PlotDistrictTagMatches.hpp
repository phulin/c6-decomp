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

class PlotDistrictTagMatches final : public GameEffects::Requirements::PlotRequirement {
    std::string m_Tag;
    bool m_bMustBeFunctioning;
    GameCore::Message::Handle m_DistrictBuiltEventHandle;
    GameCore::Message::Handle m_DistrictDestroyedEventHandle;
    GameCore::Message::Handle m_DistrictPillagedEventHandle;
    GameCore::Message::Handle m_DistrictRepairedEventHandle;
public:
    // XP2 declaration 0x23c6480
    // XP2 declaration 0x23c6560
    virtual ~PlotDistrictTagMatches();
    // XP2 declaration 0x23c6090
    static const char * GetTypeName();
    // XP2 declaration 0x23c60a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c6130
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c6580
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x23c6620
    void OnDistrictUpdated(const GameEffects::DistrictReference & district);
};

} // namespace GameEffects::Requirements
