#include "GameEffects/Requirements/CityHasBuilding.hpp"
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
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "au/GameEffects/Requirements/CityHasBuilding.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23753d0
const char * CityHasBuilding::GetTypeName() { return "REQUIREMENT_CITY_HAS_BUILDING"; }

// Linux XP2 RVA 0x23753e0
void CityHasBuilding::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23753f0
bool CityHasBuilding::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_BuildingType = GameCore::BuildingTypes(
        arguments.GetDefinitionIndex("BuildingType", GameCore::Definitions::GetBuildingDefinitions(), -1));

    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnBuildingConstructedHandle = signals_.OnBuildingConstructed.Subscribe(
        // Linux XP2 RVA 0x23fdbc0
        [this](const GameCore::City::Instance* city, const GameCore::BuildingTypes& building, int, bool) {
            OnBuildingChanged(city, building);
        });
    }
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnBuildingDestroyedHandle = signals_.OnBuildingDestroyed.Subscribe(
        // Linux XP2 RVA 0x23fdca0
        [this](const GameCore::City::Instance* city, const GameCore::BuildingTypes& building, int, bool) {
            OnBuildingChanged(city, building);
        });
    }
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnBuildingPillagedHandle = signals_.OnBuildingPillageChanged.Subscribe(
        // Linux XP2 RVA 0x23fdd80
        [this](const GameCore::City::Instance* city, const GameCore::BuildingTypes& building, bool) {
            OnBuildingChanged(city, building);
        });
    }
    return true;
}

// Linux XP2 RVA 0x2375620
// Linux XP2 RVA 0x23756d0
CityHasBuilding::~CityHasBuilding() {
    m_OnBuildingConstructedHandle.Unsubscribe();
    m_OnBuildingDestroyedHandle.Unsubscribe();
    m_OnBuildingPillagedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2375790
void CityHasBuilding::OnBuildingChanged(const GameCore::City::Instance * city, const GameCore::BuildingTypes) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23756f0
RequirementState CityHasBuilding::Test() {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (view) {
        const auto* city = view->GetCity();
        if (city) {
            const auto& owner = GameCore::Context::Globals::GetPlayer(city->GetOwner());
            const auto type = owner.GetCities().GetBuildBuilding(m_BuildingType);
            if (city->GetBuildings().HasBuilding(type) && !city->GetBuildings().IsPillaged(type))
                return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityHasBuilding.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasBuilding>> autoregCityHasBuilding;
}
