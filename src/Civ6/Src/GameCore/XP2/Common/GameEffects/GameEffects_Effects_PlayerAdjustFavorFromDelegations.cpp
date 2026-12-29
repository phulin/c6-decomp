#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_PlayerAdjustFavorFromDelegations.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/PlayerAdjustFavorFromDelegations.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dd4e0
const char * PlayerAdjustFavorFromDelegations::GetTypeName() { return "EFFECT_PLAYER_ADJUST_FAVOR_FROM_DELEGATIONS"; }

// Linux XP2 RVA 0x23dd4f0
void PlayerAdjustFavorFromDelegations::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23dd500
bool PlayerAdjustFavorFromDelegations::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23dd580
bool PlayerAdjustFavorFromDelegations::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeFavorPerDelegation(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23dd5a0
bool PlayerAdjustFavorFromDelegations::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeFavorPerDelegation(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations>> autoregPlayerAdjustFavorFromDelegations;
}
