#include "FixedPointT.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustAllGreatWorksYieldsModifier.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustAllGreatWorksYieldsModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cd3b0
const char * AdjustAllGreatWorksYieldsModifier::GetTypeName() { return "EFFECT_ADJUST_ALL_GREAT_WORKS_YIELDS_MODIFIER"; }

// Linux XP2 RVA 0x23cd3c0
void AdjustAllGreatWorksYieldsModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cd3d0
bool AdjustAllGreatWorksYieldsModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23cd450
bool AdjustAllGreatWorksYieldsModifier::Apply(GameEffects::PlayerReference object) {
    object->EditCulture().ChangeAllGreatWorksYieldReplacement(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cd470
bool AdjustAllGreatWorksYieldsModifier::Remove(GameEffects::PlayerReference object) {
    object->EditCulture().ChangeAllGreatWorksYieldReplacement(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustAllGreatWorksYieldsModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>> autoregAdjustAllGreatWorksYieldsModifier;
}
