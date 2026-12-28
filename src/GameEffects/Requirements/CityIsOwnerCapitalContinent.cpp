#include "GameEffects/Requirements/CityIsOwnerCapitalContinent.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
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
#include "GameEffects/Instance.hpp"
#include "GameEffects/Requirements/CityHasAnyWonder.hpp"
#include "GameEffects/Requirements/CityHasResourceTypeImproved.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/CityIsOwnerCapitalContinent.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2377270
const char * CityIsOwnerCapitalContinent::GetTypeName() { return "REQUIREMENT_CITY_IS_OWNER_CAPITAL_CONTINENT"; }

// Linux XP2 RVA 0x2377280
void CityIsOwnerCapitalContinent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2377360
// Linux XP2 RVA 0x23773c0
CityIsOwnerCapitalContinent::~CityIsOwnerCapitalContinent() {
    m_OnCapitalChangedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2377290
bool CityIsOwnerCapitalContinent::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    ArgumentProcessor arguments(parameters);
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCapitalChangedHandle = signals.OnCapitalCityChanged.Subscribe(
        // Linux XP2 RVA 0x23fec10
        [this](const GameCore::City::Instance* city) {
            OnCapitalChanged(city->GetOwner());
        });
    return true;
}

// Linux XP2 RVA 0x2377490
void CityIsOwnerCapitalContinent::OnCapitalChanged(GameCore::PlayerTypes player) {
    if (GetSubject()->QueryInterface<GameEffects::IPlayerInterface>()->GetPlayer()->GetID() == player) {
        Invalidate();
    }
}

// Linux XP2 RVA 0x23773e0
RequirementState CityIsOwnerCapitalContinent::Test() {
    RequirementState state = RequirementState::NotMet;
    const auto* cityInterface = GetSubject()->QueryInterface<ICityInterface>();
    if (!cityInterface) cityInterface = GetContext()->QueryInterface<ICityInterface>();
    const auto* myCity = cityInterface ? cityInterface->GetCity() : nullptr;
    if (myCity) {
        const auto ePlayer = myCity->GetOwner();
        if (ePlayer != GameCore::PlayerTypes::NO_PLAYER) {
            const auto& kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
            if (kPlayer.GetCities().GetCapitalCity()) {
                if (kPlayer.GetCapitalContinent() == myCity->GetPlot()->GetContinentType())
                    state = RequirementState::Met;
            } else {
                state = RequirementState::Met;
            }
        }
    }
    return state;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityIsOwnerCapitalContinent.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityIsOwnerCapitalContinent>> autoregCityIsOwnerCapitalContinent;
}
