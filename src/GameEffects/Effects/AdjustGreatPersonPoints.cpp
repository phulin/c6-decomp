#include "FixedPointT.inl"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustGreatPersonPoints.hpp"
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
#include "au/GameEffects/Effects/AdjustGreatPersonPoints.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234d2e0
const char * AdjustGreatPersonPoints::GetTypeName() { return "EFFECT_ADJUST_GREAT_PERSON_POINTS"; }

// Linux XP2 RVA 0x234d2f0
void AdjustGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234d300
bool AdjustGreatPersonPoints::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_GreatPersonClass = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClassType", GameCore::Definitions::GetGreatPersonClassDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234d3c0
bool AdjustGreatPersonPoints::Apply(GameEffects::PlayerReference object) {
    object->EditGreatPeoplePoints().ChangeBonusPointsPerTurn(m_GreatPersonClass, m_Amount);
    return false;
}

// Linux XP2 RVA 0x234d410
bool AdjustGreatPersonPoints::Remove(GameEffects::PlayerReference object) {
    object->EditGreatPeoplePoints().ChangeBonusPointsPerTurn(m_GreatPersonClass, -m_Amount);
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustGreatPersonPoints.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPoints>> autoregAdjustGreatPersonPoints;
}
