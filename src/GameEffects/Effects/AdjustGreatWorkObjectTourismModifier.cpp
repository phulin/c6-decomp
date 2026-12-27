#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustGreatWorkObjectTourismModifier.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustGreatWorkObjectTourismModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d13b0
const char * AdjustGreatWorkObjectTourismModifier::GetTypeName() { return "EFFECT_ADJUST_GREAT_WORK_OBJECT_TOURISM_MODIFIER"; }

// Linux XP2 RVA 0x23d13c0
void AdjustGreatWorkObjectTourismModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d13d0
bool AdjustGreatWorkObjectTourismModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_greatWorkObjectType = GameCore::GreatWorkObjectTypes(args.GetDefinitionIndex("GreatWorkObjectType", GameCore::Definitions::GetGreatWorkObjectTypeDefinitions(), -1));
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d1490
bool AdjustGreatWorkObjectTourismModifier::Apply(GameEffects::PlayerReference object) {
    object->EditCulture().ChangeGreatWorkObjectTourismModifier(m_greatWorkObjectType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d14b0
bool AdjustGreatWorkObjectTourismModifier::Remove(GameEffects::PlayerReference object) {
    object->EditCulture().ChangeGreatWorkObjectTourismModifier(m_greatWorkObjectType, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustGreatWorkObjectTourismModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier>> autoregAdjustGreatWorkObjectTourismModifier;
}
