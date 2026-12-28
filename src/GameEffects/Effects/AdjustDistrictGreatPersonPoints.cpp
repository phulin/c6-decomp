#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustDistrictGreatPersonPoints.hpp"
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
#include "au/GameEffects/Effects/AdjustDistrictGreatPersonPoints.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a4a10
const char * AdjustDistrictGreatPersonPoints::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_GREAT_PERSON_POINTS"; }

// Linux XP2 RVA 0x23a4a20
void AdjustDistrictGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a4a30
bool AdjustDistrictGreatPersonPoints::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Type = args.GetBooleanValue("Multiplicative", false);
    m_Amount = args.GetNumericValue("Amount", 0);
    m_GreatPersonClassType = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClassType", GameCore::Definitions::GetGreatPersonClassDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23a4b20
bool AdjustDistrictGreatPersonPoints::Apply(GameEffects::DistrictReference object) {
    if (m_GreatPersonClassType != static_cast<GameCore::GreatPersonClassTypes>(-1)) {
        object->ChangeGreatPersonPointChange(m_GreatPersonClassType, m_Amount);
    } else if (!m_Type) {
        object->ChangeGreatPersonPointAdjuster(m_Amount);
    } else {
        object->ChangeGreatPersonPointMultiplier(m_Amount);
    }
    return true;
}

// Linux XP2 RVA 0x23a4ba0
bool AdjustDistrictGreatPersonPoints::Remove(GameEffects::DistrictReference object) {
    if (m_GreatPersonClassType != static_cast<GameCore::GreatPersonClassTypes>(-1)) {
        object->ChangeGreatPersonPointChange(m_GreatPersonClassType, -m_Amount);
    } else if (!m_Type) {
        object->ChangeGreatPersonPointAdjuster(-m_Amount);
    } else {
        object->ChangeGreatPersonPointMultiplier(-m_Amount);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDistrictGreatPersonPoints.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints>> autoregAdjustDistrictGreatPersonPoints;
}
