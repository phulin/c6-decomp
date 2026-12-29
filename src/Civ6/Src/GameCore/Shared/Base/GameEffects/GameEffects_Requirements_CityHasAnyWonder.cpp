#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasAnyWonder.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "au/GameEffects/Requirements/CityHasAnyWonder.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2375040
void CityHasAnyWonder::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2375180
// Linux XP2 RVA 0x2375200
CityHasAnyWonder::~CityHasAnyWonder() {
    m_OnBuildingConstructedHandle.Unsubscribe();
    m_OnBuildingDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2375030
const char* CityHasAnyWonder::GetTypeName() {
    return "REQUIREMENT_CITY_HAS_ANY_WONDER";
}

// Linux XP2 RVA 0x23752d0
void CityHasAnyWonder::OnBuildingConstructed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x2375350
void CityHasAnyWonder::OnBuildingDestroyed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x2375050
bool CityHasAnyWonder::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnBuildingConstructedHandle = signals.OnBuildingConstructed.Subscribe(
        // Linux XP2 RVA 0x23fda00
        [this](const GameCore::City::Instance* city, const GameCore::BuildingTypes& eBuilding, int, bool) {
            OnBuildingConstructed(city, eBuilding);
        });
#ifdef _MSC_VER
    auto& destructionSignals = parameters.GameEffects.GetSignals();
#else
    auto& destructionSignals = signals;
#endif
    m_OnBuildingDestroyedHandle = destructionSignals.OnBuildingDestroyed.Subscribe(
        // Linux XP2 RVA 0x23fdae0
        [this](const GameCore::City::Instance* city, const GameCore::BuildingTypes& eBuilding, int, bool) {
            OnBuildingDestroyed(city, eBuilding);
        });
    return true;
}

// Linux XP2 RVA 0x2375220
RequirementState CityHasAnyWonder::Test() {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* city = view ? view->GetCity() : nullptr;
    if (!city) return RequirementState::NotMet;
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    for (auto building = buildings.begin(), end = buildings.end(); building != end; ++building) {
        const auto type = static_cast<GameCore::BuildingTypes>((*building)->GetCollectionIndex());
        if (city->GetBuildings().HasBuilding(type) && (*building)->IsIsWonder()) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasAnyWonder.h"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasAnyWonder>> autoregCityHasAnyWonder;
}
