#include "GameEffects/Requirements/CityIsPowered.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/CityHasAnyWonder.hpp"
#include "GameEffects/Requirements/CityHasResourceTypeImproved.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "au/GameEffects/Requirements/CityIsPowered.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f2100
const char * CityIsPowered::GetTypeName() { return "REQUIREMENT_CITY_IS_POWERED"; }

// Linux XP2 RVA 0x23f2110
void CityIsPowered::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f21d0
// Linux XP2 RVA 0x23f2230
CityIsPowered::~CityIsPowered() {
    m_OnCityPowerChanged.Unsubscribe();
}

// Linux XP2 RVA 0x23f22a0
void CityIsPowered::OnCityPowerChanged(const GameCore::City::Instance * city, bool) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23f2250
RequirementState CityIsPowered::Test() {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (view) {
        const auto* city = view->GetCity();
        if (city && city->GetPower().IsFullyPowered()) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23f2120
bool CityIsPowered::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityPowerChanged = signals.OnCityPowerChanged.Subscribe(
        // Linux XP2 RVA 0x241a360
        [this](const GameCore::City::Instance* city, bool powered) {
            OnCityPowerChanged(city, powered);
        });
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityIsPowered.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityIsPowered>> autoregCityIsPowered;
}
