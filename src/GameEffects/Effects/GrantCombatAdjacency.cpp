#include "GameEffects/Effects/GrantCombatAdjacency.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantCombatAdjacency.cpp.h"

// Linux XP2 RVA 0x236a140
bool GameEffects::Effects::GrantCombatAdjacency::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236a090
const char * GrantCombatAdjacency::GetTypeName() { return "EFFECT_GRANT_COMBAT_ADJACENCY"; }

// Linux XP2 RVA 0x236a0a0
void GrantCombatAdjacency::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236a0b0
bool GrantCombatAdjacency::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Enable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x236a110
bool GrantCombatAdjacency::Apply(GameEffects::PlayerReference object) {
    object->SetCombatAdjacency(m_Enable);
    return true;
}

// Linux XP2 RVA 0x236a130
bool GrantCombatAdjacency::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantCombatAdjacency.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCombatAdjacency>> autoregGrantCombatAdjacency;
}
