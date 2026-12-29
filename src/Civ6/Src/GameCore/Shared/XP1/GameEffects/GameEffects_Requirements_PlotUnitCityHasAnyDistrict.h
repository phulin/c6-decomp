#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::District { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlotUnitCityHasAnyDistrict final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::DistrictTypes m_eDistrictType;
    bool m_bMustBeFunctioning;
    GameCore::Message::Handle m_OnUnitMovedEventHandle;
    GameCore::Message::Handle m_OnDistrictConstructedHandle;
    GameCore::Message::Handle m_OnDistrictDestroyedHandle;
    GameCore::Message::Handle m_OnDistrictPillagedHandle;
    GameCore::Message::Handle m_OnDistrictRepairedHandle;
public:
    // XP2 declaration 0x23c84c0
    // XP2 declaration 0x23c85b0
    virtual ~PlotUnitCityHasAnyDistrict();
    // XP2 declaration 0x23c8150
    static const char * GetTypeName();
    // XP2 declaration 0x23c8160
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c81c0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c85d0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23c8680
    void OnUnitMoved(GameCore::Unit::Instance * pUnit, const GameCore::PlotCoord &, const GameCore::PlotCoord &);
    // XP2 declaration 0x23c86f0
    void OnDistrictUpdated(const GameCore::District::Instance * district);
};

} // namespace GameEffects::Requirements
