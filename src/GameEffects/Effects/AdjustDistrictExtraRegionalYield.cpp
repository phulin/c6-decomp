#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustDistrictExtraRegionalYield.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustDistrictExtraRegionalYield.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234a660
const char * AdjustDistrictExtraRegionalYield::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_EXTRA_REGIONAL_YIELD"; }

// Linux XP2 RVA 0x234a670
void AdjustDistrictExtraRegionalYield::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234a680
bool AdjustDistrictExtraRegionalYield::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_YieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234a740
bool AdjustDistrictExtraRegionalYield::Apply(GameEffects::DistrictReference object) {
    object->ChangeExtraRegionalYield(m_YieldType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x234a760
bool AdjustDistrictExtraRegionalYield::Remove(GameEffects::DistrictReference object) {
    object->ChangeExtraRegionalYield(m_YieldType, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDistrictExtraRegionalYield.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalYield>> autoregAdjustDistrictExtraRegionalYield;
}
