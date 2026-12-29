#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_ReplaceGovernmentSlotType.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType>> autoregReplaceGovernmentSlotType;
}
