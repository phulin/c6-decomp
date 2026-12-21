#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPopulationFromPlot.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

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

// Linux XP2 RVA 0x2353680
bool AdjustPopulationFromPlot::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) { return false; }

} // namespace GameEffects::Effects
