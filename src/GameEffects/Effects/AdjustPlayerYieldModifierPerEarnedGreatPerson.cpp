#include "FixedPointT.inl"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerYieldModifierPerEarnedGreatPerson.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerYieldModifierPerEarnedGreatPerson.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2352af0
const char * AdjustPlayerYieldModifierPerEarnedGreatPerson::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_MODIFIER_PER_EARNED_GREAT_PERSON"; }

// Linux XP2 RVA 0x2352b00
void AdjustPlayerYieldModifierPerEarnedGreatPerson::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2352b10
bool AdjustPlayerYieldModifierPerEarnedGreatPerson::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), 0));
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2352bd0
bool AdjustPlayerYieldModifierPerEarnedGreatPerson::Apply(GameEffects::PlayerReference object) {
    object->EditGreatPeoplePoints().ChangeYieldModifierPerEarnedGreatPerson(m_Yield, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2352c20
bool AdjustPlayerYieldModifierPerEarnedGreatPerson::Remove(GameEffects::PlayerReference object) {
    object->EditGreatPeoplePoints().ChangeYieldModifierPerEarnedGreatPerson(m_Yield, GameCore::FixedPoint(static_cast<int>(0u - m_Amount)));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerYieldModifierPerEarnedGreatPerson.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson>> autoregAdjustPlayerYieldModifierPerEarnedGreatPerson;
}
