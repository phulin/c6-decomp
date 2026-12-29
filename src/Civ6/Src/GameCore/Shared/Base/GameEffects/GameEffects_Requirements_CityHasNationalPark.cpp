#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasNationalPark.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasAnyWonder.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasResourceTypeImproved.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "au/GameEffects/Requirements/CityHasNationalPark.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2376590
const char * CityHasNationalPark::GetTypeName() { return "REQUIREMENT_CITY_HAS_NATIONAL_PARK"; }

// Linux XP2 RVA 0x23765a0
void CityHasNationalPark::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2376660
// Linux XP2 RVA 0x23766c0
CityHasNationalPark::~CityHasNationalPark() {
    m_OnNationalParkBuiltHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23765b0
bool CityHasNationalPark::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnNationalParkBuiltHandle = signals.OnNationalParkConstructed.Subscribe(
        // Linux XP2 RVA 0x23fe4d0
        [this](GameCore::PlayerTypes ePlayer, GameCore::PlotCoord kLocation) {
            OnNationalParkBuilt(ePlayer, kLocation);
        });
    return true;
}

// Linux XP2 RVA 0x23766e0
RequirementState CityHasNationalPark::Test() {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (view) {
        const auto* city = view->GetCity();
        if (city && GameCore::Game::NationalParks::Get().GetParkTourismForCity(city) > 0)
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2376730
void CityHasNationalPark::OnNationalParkBuilt(GameCore::PlayerTypes, GameCore::PlotCoord location) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (!view) return;
    const auto* city = view->GetCity();
    const auto* plot = GameCore::Context::Globals::GetMap()->GetPlot(location);
    if (!city || !plot) return;

    const auto cityId = city->GetComponentID();
    const auto owningCity = plot->GetCityAttributes().GetOwningCity();
    if (cityId == owningCity) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasNationalPark>> autoregCityHasNationalPark;
}
