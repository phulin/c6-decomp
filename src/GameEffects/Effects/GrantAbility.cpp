#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantAbility.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantAbility.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2369910
const char * GrantAbility::GetTypeName() { return "EFFECT_GRANT_ABILITY"; }

// Linux XP2 RVA 0x2369920
void GrantAbility::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2369930
bool GrantAbility::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Ability = GameCore::UnitAbilityTypes(
        args.GetDefinitionIndex("AbilityType", GameCore::Definitions::GetUnitAbilityDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23699a0
bool GrantAbility::Apply(GameEffects::UnitReference object) {
    object->AddAbilityCount(m_Ability);
    return true;
}

// Linux XP2 RVA 0x23699c0
bool GrantAbility::Remove(GameEffects::UnitReference object) {
    object->RemoveAbilityCount(m_Ability);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantAbility.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAbility>> autoregGrantAbility;
}
