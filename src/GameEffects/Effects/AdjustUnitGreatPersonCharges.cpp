#include "FixedPointT.inl"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameEffects/Effects/AdjustUnitGreatPersonCharges.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitGreatPersonCharges.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357f80
const char * AdjustUnitGreatPersonCharges::GetTypeName() { return "EFFECT_ADJUST_UNIT_GREAT_PERSON_CHARGES"; }

// Linux XP2 RVA 0x2357f90
void AdjustUnitGreatPersonCharges::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2357fa0
bool AdjustUnitGreatPersonCharges::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2358020
bool AdjustUnitGreatPersonCharges::Apply(GameEffects::UnitReference object) {
    object->EditGreatPerson().ChangeActionCharges(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2358040
bool AdjustUnitGreatPersonCharges::Remove(GameEffects::UnitReference object) {
    object->EditGreatPerson().ChangeActionCharges(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitGreatPersonCharges.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPersonCharges>> autoregAdjustUnitGreatPersonCharges;
}
