#include "FixedPointT.inl"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustGreatPersonPointPercent.hpp"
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
#include "au/GameEffects/Effects/AdjustGreatPersonPointPercent.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234d1c0
const char * AdjustGreatPersonPointPercent::GetTypeName() { return "EFFECT_ADJUST_GREAT_PERSON_POINTS_PERCENT"; }

// Linux XP2 RVA 0x234d1d0
void AdjustGreatPersonPointPercent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234d1e0
bool AdjustGreatPersonPointPercent::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_GreatPersonClass = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClassType", GameCore::Definitions::GetGreatPersonClassDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234d2a0
bool AdjustGreatPersonPointPercent::Apply(GameEffects::PlayerReference object) {
    object->EditGreatPeoplePoints().ChangeBonusPointsPerTurnPercent(m_GreatPersonClass, m_Amount);
    return false;
}

// Linux XP2 RVA 0x234d2c0
bool AdjustGreatPersonPointPercent::Remove(GameEffects::PlayerReference object) {
    object->EditGreatPeoplePoints().ChangeBonusPointsPerTurnPercent(m_GreatPersonClass, static_cast<int>(0u - m_Amount));
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustGreatPersonPointPercent.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointPercent>> autoregAdjustGreatPersonPointPercent;
}
