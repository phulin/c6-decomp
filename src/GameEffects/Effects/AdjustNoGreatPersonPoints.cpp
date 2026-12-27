#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustNoGreatPersonPoints.hpp"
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
#include "au/GameEffects/Effects/AdjustNoGreatPersonPoints.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d2290
const char * AdjustNoGreatPersonPoints::GetTypeName() { return "EFFECT_ADJUST_NO_GREAT_PERSON_POINTS"; }

// Linux XP2 RVA 0x23d22a0
void AdjustNoGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d22b0
bool AdjustNoGreatPersonPoints::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_GreatPersonClass = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClassType", GameCore::Definitions::GetGreatPersonClassDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23d2320
bool AdjustNoGreatPersonPoints::Apply(GameEffects::PlayerReference object) {
    object->EditGreatPeoplePoints().SetGreatPersonClassNoPoints(m_GreatPersonClass, true);
    return true;
}

// Linux XP2 RVA 0x23d2340
bool AdjustNoGreatPersonPoints::Remove(GameEffects::PlayerReference object) {
    object->EditGreatPeoplePoints().SetGreatPersonClassNoPoints(m_GreatPersonClass, false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustNoGreatPersonPoints.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoGreatPersonPoints>> autoregAdjustNoGreatPersonPoints;
}
