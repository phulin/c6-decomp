#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPopulationFromPlot.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "au/GameEffects/Effects/AdjustPopulationFromPlot.cpp.h"

// Linux XP2 RVA 0x2353690
bool GameEffects::Effects::AdjustPopulationFromPlot::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23534e0
const char * AdjustPopulationFromPlot::GetTypeName() { return "EFFECT_ADJUST_POPULATION_FROM_PLOT"; }

// Linux XP2 RVA 0x23534f0
void AdjustPopulationFromPlot::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2353500
bool AdjustPopulationFromPlot::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Owner = parameters.Owner;
    return true;
}

// Linux XP2 RVA 0x23535d0
bool AdjustPopulationFromPlot::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto * subject = object->QueryInterface<IPlotInterface>();
    if (!subject) return false;
    if (!subject->GetPlotLocation().IsValid() || !subject->GetPlot()) return true;
    const auto * plot = subject->GetPlot();
    auto * city = GameCore::City::CManager::EditCity(plot->GetCityAttributes().GetOwningCity());
    if (city && city->GetPopulation() + m_Amount > 0) city->ChangePopulation(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2353680
bool AdjustPopulationFromPlot::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationFromPlot>> autoregAdjustPopulationFromPlot;
}
