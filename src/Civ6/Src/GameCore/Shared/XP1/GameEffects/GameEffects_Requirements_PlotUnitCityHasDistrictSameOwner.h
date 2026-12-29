#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::District { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotRequirement.h"

namespace GameEffects::Requirements {

class PlotUnitCityHasDistrictSameOwner final : public GameEffects::Requirements::PlotRequirement {
    GameCore::DistrictTypes m_eDistrictType;
    bool m_bExactMatch;
    bool m_bMustBeFunctioning;
    GameCore::Message::Handle m_OnDistrictConstructedHandle;
    GameCore::Message::Handle m_OnDistrictDestroyedHandle;
    GameCore::Message::Handle m_OnDistrictPillagedHandle;
    GameCore::Message::Handle m_OnDistrictRepairedHandle;
public:
    // XP2 declaration 0x23c8b50
    // XP2 declaration 0x23c8c20
    virtual ~PlotUnitCityHasDistrictSameOwner();
    // XP2 declaration 0x23c8750
    static const char * GetTypeName();
    // XP2 declaration 0x23c8760
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c8850
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c8c40
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x23c8d10
    void OnDistrictUpdated(const GameCore::District::Instance * district);
};

} // namespace GameEffects::Requirements
