#include "GameEffects/ArgumentProcessor.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantPlayerYieldUnitCost.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236c2f0
const char * GrantPlayerYieldUnitCost::GetTypeName() { return "EFFECT_GRANT_PLAYER_YIELD_PERCENT_UNIT_COST"; }

// Linux XP2 RVA 0x236c300
void GrantPlayerYieldUnitCost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236c530
bool GrantPlayerYieldUnitCost::Remove(GameEffects::UnitReference object) { return true; }

// Linux XP2 RVA 0x236c310
bool GrantPlayerYieldUnitCost::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), 0));
    m_UnitCostPercent = args.GetNumericValue("UnitCostPercent", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects
