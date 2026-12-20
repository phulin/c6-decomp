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
    m_OnNationalParkBuiltHandle = parameters.GameEffects.GetSignals().OnNationalParkConstructed.Subscribe(
        // Linux XP2 RVA 0x23fe4d0
        [this](GameCore::PlayerTypes ePlayer, GameCore::PlotCoord kLocation) {
            OnNationalParkBuilt(ePlayer, kLocation);
        });
    return true;
}

// Linux XP2 RVA 0x23766e0
RequirementState CityHasNationalPark::Test() {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* city = view ? view->GetCity() : nullptr;
    return city && GameCore::Game::NationalParks::Get().GetParkTourismForCity(city) > 0
        ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
