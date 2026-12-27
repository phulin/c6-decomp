#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/DistrictReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/PlotRequirement.hpp"

namespace GameEffects::Requirements {

class PlotDistrictTypeMatches final : public GameEffects::Requirements::PlotRequirement {
    GameCore::DistrictTypes m_eDistrictType;
    bool m_bExactMatch;
    bool m_bMustBeFunctioning;
    GameCore::Message::Handle m_DistrictBuiltEventHandle;
    GameCore::Message::Handle m_DistrictDestroyedEventHandle;
    GameCore::Message::Handle m_DistrictPillagedEventHandle;
    GameCore::Message::Handle m_DistrictRepairedEventHandle;
public:
    // XP2 declaration 0x23c6a60
    // XP2 declaration 0x23c6b30
    virtual ~PlotDistrictTypeMatches();
    // XP2 declaration 0x23c6680
    static const char * GetTypeName();
    // XP2 declaration 0x23c6690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c6770
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c6b50
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x23c6be0
    void OnDistrictUpdated(const GameEffects::DistrictReference & district);
};

} // namespace GameEffects::Requirements
