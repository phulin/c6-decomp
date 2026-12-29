#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotRequirement.h"

namespace GameEffects::Requirements {

class PlotWonderEra final : public GameEffects::Requirements::PlotRequirement {
protected:
    GameCore::Message::Handle m_OnBuildingConstructedHandle;
    GameCore::Message::Handle m_OnBuildingDestroyedHandle;
    GameCore::Message::Handle m_OnBuildingPillagedHandle;
    GameCore::EraTypes m_EraAtLeastIndex;
    GameCore::EraTypes m_EraAtMostIndex;
public:
    // XP2 declaration 0x2390b10
    // XP2 declaration 0x2390bc0
    virtual ~PlotWonderEra();
    // XP2 declaration 0x2390830
    static const char * GetTypeName();
    // XP2 declaration 0x2390840
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2390850
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2390be0
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
protected:
    // XP2 declaration 0x2390d00
    void OnBuildingConstructed(const GameCore::City::Instance * city, const GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2390d80
    void OnBuildingDestroyed(const GameCore::City::Instance * city, const GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2390e00
    void OnBuildingPillageChanged(const GameCore::City::Instance * city, const GameCore::BuildingTypes eBuilding);
};

} // namespace GameEffects::Requirements
