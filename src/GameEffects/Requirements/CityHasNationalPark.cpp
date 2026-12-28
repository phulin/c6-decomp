#include "GameEffects/Requirements/CityHasNationalPark.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/CityHasAnyWonder.hpp"
#include "GameEffects/Requirements/CityHasResourceTypeImproved.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityHasNationalPark.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasNationalPark>> autoregCityHasNationalPark;
}
