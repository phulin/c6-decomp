#include "FixedPointT.inl"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustGreatPersonPatronageDiscountPercent.hpp"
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
#include "au/GameEffects/Effects/AdjustGreatPersonPatronageDiscountPercent.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234d0a0
const char * AdjustGreatPersonPatronageDiscountPercent::GetTypeName() { return "EFFECT_ADJUST_GREAT_PERSON_PATRONAGE_DISCOUNT_PERCENT"; }

// Linux XP2 RVA 0x234d0b0
void AdjustGreatPersonPatronageDiscountPercent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234d0c0
bool AdjustGreatPersonPatronageDiscountPercent::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234d180
bool AdjustGreatPersonPatronageDiscountPercent::Apply(GameEffects::PlayerReference object) {
    object->EditGreatPeoplePoints().ChangePatronageDiscountPercent(m_YieldType, m_Amount);
    return false;
}

// Linux XP2 RVA 0x234d1a0
bool AdjustGreatPersonPatronageDiscountPercent::Remove(GameEffects::PlayerReference object) {
    object->EditGreatPeoplePoints().ChangePatronageDiscountPercent(m_YieldType, static_cast<int>(0u - m_Amount));
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustGreatPersonPatronageDiscountPercent.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent>> autoregAdjustGreatPersonPatronageDiscountPercent;
}
