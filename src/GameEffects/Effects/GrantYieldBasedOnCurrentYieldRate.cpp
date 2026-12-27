#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "GameEffects/Effects/GrantYieldBasedOnCurrentYieldRate.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantYieldBasedOnCurrentYieldRate.cpp.h"

// Linux XP2 RVA 0x236ef00
bool GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236ed60
const char * GrantYieldBasedOnCurrentYieldRate::GetTypeName() { return "EFFECT_GRANT_YIELD_BASED_ON_CURRENT_YIELD_RATE"; }

// Linux XP2 RVA 0x236ed70
void GrantYieldBasedOnCurrentYieldRate::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236eef0
bool GrantYieldBasedOnCurrentYieldRate::Remove(GameEffects::PlayerReference object) { return false; }

// Linux XP2 RVA 0x236ed80
bool GrantYieldBasedOnCurrentYieldRate::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_YieldToGrant = GameCore::YieldTypes(args.GetDefinitionIndex(
        "YieldToGrant", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_YieldToBaseOn = GameCore::YieldTypes(args.GetDefinitionIndex(
        "YieldToBaseOn", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Multiplier = args.GetNumericValue("Multiplier", ArgumentNumeric(0));
    return true;
}

// Linux XP2 RVA 0x236ee80
bool GrantYieldBasedOnCurrentYieldRate::Apply(GameEffects::PlayerReference object) {
    const GameCore::FixedPoint scaledYield = object->GetYieldRate(m_YieldToBaseOn) * m_Multiplier;
    object->GrantYield(m_YieldToGrant, GameCore::FixedPoint(scaledYield.AsInt()));
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantYieldBasedOnCurrentYieldRate.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>> autoregGrantYieldBasedOnCurrentYieldRate;
}
