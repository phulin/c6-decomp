#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/Effects/AdjustUnitGreatPeoplePointsPerKill.hpp"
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
#include "au/GameEffects/Effects/AdjustUnitGreatPeoplePointsPerKill.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357cf0
const char * AdjustUnitGreatPeoplePointsPerKill::GetTypeName() { return "EFFECT_ADJUST_GREAT_PEOPLE_POINTS_PER_KILL"; }

// Linux XP2 RVA 0x2357d00
void AdjustUnitGreatPeoplePointsPerKill::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Argument("Amount")
        .ArgumentType("int");
    info.Argument("GreatPersonClassType")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_GREAT_PERSON_CLASS")
        .IsRequired();
}

// Linux XP2 RVA 0x2357d60
bool AdjustUnitGreatPeoplePointsPerKill::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_GreatPersonClassType = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClassType", GameCore::Definitions::GetGreatPersonClassDefinitions(), -1));
    return int(m_GreatPersonClassType) != -1;
}

// Linux XP2 RVA 0x2357e20
bool AdjustUnitGreatPeoplePointsPerKill::Apply(GameEffects::UnitReference object) {
    if (object) object->ChangeBonusPointsPerKill(m_GreatPersonClassType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x2357e40
bool AdjustUnitGreatPeoplePointsPerKill::Remove(GameEffects::UnitReference object) {
    if (object) object->ChangeBonusPointsPerKill(m_GreatPersonClassType, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitGreatPeoplePointsPerKill.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill>> autoregAdjustUnitGreatPeoplePointsPerKill;
}
