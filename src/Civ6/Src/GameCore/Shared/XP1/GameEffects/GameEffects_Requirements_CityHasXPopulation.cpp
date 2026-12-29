#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityHasXPopulation.h"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "au/GameEffects/Requirements/CityHasXPopulation.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b2830
const char * CityHasXPopulation::GetTypeName() { return "REQUIREMENT_CITY_HAS_X_POPULATION"; }

// Linux XP2 RVA 0x23b2840
void CityHasXPopulation::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b2850
bool CityHasXPopulation::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityPopulationChangedHandle = signals.OnCityPopulationChanged.Subscribe(
        // Linux XP2 RVA 0x2410500
        [this](const GameCore::City::Instance* city, int change) {
            OnCityPopulationChanged(city, change);
        });
    return true;
}

// Linux XP2 RVA 0x23b2980
// Linux XP2 RVA 0x23b29e0
CityHasXPopulation::~CityHasXPopulation() {
    m_OnCityPopulationChangedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b2a00
RequirementState CityHasXPopulation::Test() {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (!view) view = GetContext()->QueryInterface<ICityInterface>();
    const auto* city = view ? view->GetCity() : nullptr;
    if (city && city->GetPopulation() >= m_Amount) return RequirementState::Met;
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b2a60
void CityHasXPopulation::OnCityPopulationChanged(const GameCore::City::Instance* city, int) {
    if (!city) return;
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (!view) return;
    const auto* subject = view->GetCity();
    if (subject && subject->GetID() == city->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasXPopulation>> autoregCityHasXPopulation;
}
