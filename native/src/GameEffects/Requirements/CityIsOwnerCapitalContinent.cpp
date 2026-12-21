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
    m_OnCapitalChangedHandle = parameters.GameEffects.GetSignals().OnCapitalCityChanged.Subscribe(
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
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (!view) view = GetContext()->QueryInterface<ICityInterface>();
    const auto* city = view ? view->GetCity() : nullptr;
    if (!city) return RequirementState::NotMet;
    const auto owner = city->GetOwner();
    if (owner == GameCore::PlayerTypes::NO_PLAYER) return RequirementState::NotMet;
    const auto& player = GameCore::Context::Globals::GetPlayer(owner);
    if (!player.GetCities().GetCapitalCity()) return RequirementState::Met;
    const auto continent = player.GetCapitalContinent();
    return continent == city->GetPlot()->GetContinentType() ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
