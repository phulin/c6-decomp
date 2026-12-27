#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustUnitGreatPeoplePointsPerKillStrength.hpp"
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
#include "au/GameEffects/Effects/AdjustUnitGreatPeoplePointsPerKillStrength.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357e60
const char * AdjustUnitGreatPeoplePointsPerKillStrength::GetTypeName() { return "EFFECT_ADJUST_GREAT_PEOPLE_POINTS_PER_KILL_BY_DEFEATED_STRENGTH"; }

// Linux XP2 RVA 0x2357e70
void AdjustUnitGreatPeoplePointsPerKillStrength::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2357e80
bool AdjustUnitGreatPeoplePointsPerKillStrength::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_GreatPersonClassType = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClassType", GameCore::Definitions::GetGreatPersonClassDefinitions(), -1));
    return int(m_GreatPersonClassType) != -1;
}

// Linux XP2 RVA 0x2357f40
bool AdjustUnitGreatPeoplePointsPerKillStrength::Apply(GameEffects::UnitReference object) {
    if (object) object->ChangeBonusPointsPerKillStrength(m_GreatPersonClassType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x2357f60
bool AdjustUnitGreatPeoplePointsPerKillStrength::Remove(GameEffects::UnitReference object) {
    if (object) object->ChangeBonusPointsPerKillStrength(m_GreatPersonClassType, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitGreatPeoplePointsPerKillStrength.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength>> autoregAdjustUnitGreatPeoplePointsPerKillStrength;
}
