#include "GameEffects/Requirements/CityHasBuildingTier.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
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
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "au/GameEffects/Requirements/CityHasBuildingTier.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f1d00
const char * CityHasBuildingTier::GetTypeName() { return "REQUIREMENT_CITY_HAS_GOVERNMENT_BUILDING_TIER"; }

// Linux XP2 RVA 0x23f1d10
void CityHasBuildingTier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f1d20
bool CityHasBuildingTier::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor arguments(parameters);
    m_BuildingTier = GameCore::Utilities::MakeHash(
        arguments.GetStringValue("GovernmentBuildingTier", "").c_str());

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnBuildingConstructedHandle = signals.OnBuildingConstructed.Subscribe(
        // Linux XP2 RVA 0x241a1a0
        [this](const GameCore::City::Instance* city,
               const GameCore::BuildingTypes& building, int, bool) {
            OnBuildingConstructed(city, building);
        });
    m_OnBuildingDestroyedHandle = signals.OnBuildingDestroyed.Subscribe(
        // Linux XP2 RVA 0x241a280
        [this](const GameCore::City::Instance* city,
               const GameCore::BuildingTypes& building, int, bool) {
            OnBuildingDestroyed(city, building);
        });
    return true;
}

// Linux XP2 RVA 0x23f1ef0
// Linux XP2 RVA 0x23f1f70
CityHasBuildingTier::~CityHasBuildingTier() {
    m_OnBuildingConstructedHandle.Unsubscribe();
    m_OnBuildingDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23f2000
void CityHasBuildingTier::OnBuildingConstructed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23f2080
void CityHasBuildingTier::OnBuildingDestroyed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23f1f90
RequirementState CityHasBuildingTier::Test() {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (view) {
        const auto* city = view->GetCity();
        if (city) {
            GameCore::Context::Globals::GetPlayer(city->GetOwner());
            if (city->GetBuildings().HasGovernmentTierBuilding(m_BuildingTier))
                return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityHasBuildingTier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasBuildingTier>> autoregCityHasBuildingTier;
}
