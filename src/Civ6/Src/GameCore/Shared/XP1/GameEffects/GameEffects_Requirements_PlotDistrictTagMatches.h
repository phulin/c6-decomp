#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotRequirement.h"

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
