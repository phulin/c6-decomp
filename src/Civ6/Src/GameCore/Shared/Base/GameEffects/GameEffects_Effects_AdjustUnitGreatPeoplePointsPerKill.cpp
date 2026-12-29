#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitGreatPeoplePointsPerKill.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill>> autoregAdjustUnitGreatPeoplePointsPerKill;
}
