#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/ReplaceGovernmentSlotType.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/ReplaceGovernmentSlotType.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aeda0
const char * ReplaceGovernmentSlotType::GetTypeName() { return "EFFECT_REPLACE_PLAYER_GOVERNMENT_SLOT_TYPE"; }

// Linux XP2 RVA 0x23aedb0
void ReplaceGovernmentSlotType::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("AddedGovernmentSlotType")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .IsRequired();
    info.Argument("ReplacedGovernmentSlotType")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .IsRequired();
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aee10
bool ReplaceGovernmentSlotType::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    const auto & governmentSlotDefinitions = GameCore::Definitions::GetGovernmentSlotDefinitions();
    m_eAddedGovernmentSlotType = GameCore::GovernmentSlotTypes(
        args.GetDefinitionIndex("AddedGovernmentSlotType", governmentSlotDefinitions, -1));
    m_eReplacedGovernmentSlotType = GameCore::GovernmentSlotTypes(
        args.GetDefinitionIndex("ReplacedGovernmentSlotType", governmentSlotDefinitions, -1));
    m_bReplacesAll = args.GetBooleanValue("ReplacesAll", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/ReplaceGovernmentSlotType.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType>> autoregReplaceGovernmentSlotType;
}
