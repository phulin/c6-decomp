#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasAnyWonder.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasResourceTypeImproved.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasBuilding>> autoregCityHasBuilding;
}
