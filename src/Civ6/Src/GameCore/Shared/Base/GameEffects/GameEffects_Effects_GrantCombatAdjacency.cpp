#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantCombatAdjacency.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCombatAdjacency>> autoregGrantCombatAdjacency;
}
