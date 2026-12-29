#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::District { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotRequirement.h"

namespace GameEffects::Requirements {

class PlotHasAnyDistrict final : public GameEffects::Requirements::PlotRequirement {
    bool m_bMustBeFunctioning;
    GameCore::Message::Handle m_DistrictConstructedEventHandle;
    GameCore::Message::Handle m_DistrictDestroyedEventHandle;
    GameCore::Message::Handle m_DistrictPillagedEventHandle;
    GameCore::Message::Handle m_DistrictRepairedEventHandle;
public:
    // XP2 declaration 0x23c6f10
    // XP2 declaration 0x23c6fe0
    virtual ~PlotHasAnyDistrict();
    // XP2 declaration 0x23c6c40
    static const char * GetTypeName();
    // XP2 declaration 0x23c6c50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c6cb0
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c7000
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x23c70a0
    void OnDistrictUpdated(const GameCore::District::Instance * district);
};

} // namespace GameEffects::Requirements
