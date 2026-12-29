#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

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

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
namespace GameEffects::Requirements {
inline void PlotWonderEra::OnBuildingConstructed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes eBuilding) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    if (!buildings.At(static_cast<uint32_t>(eBuilding))->IsIsWonder()) return;
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetOwner() == city->GetOwner()) Invalidate();
}
}
namespace GameEffects::Requirements {
inline void PlotWonderEra::OnBuildingDestroyed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes eBuilding) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    if (!buildings.At(static_cast<uint32_t>(eBuilding))->IsIsWonder()) return;
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetOwner() == city->GetOwner()) Invalidate();
}
}
namespace GameEffects::Requirements {
inline void PlotWonderEra::OnBuildingPillageChanged(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes eBuilding) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    if (!buildings.At(static_cast<uint32_t>(eBuilding))->IsIsWonder()) return;
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetOwner() == city->GetOwner()) Invalidate();
}
}
