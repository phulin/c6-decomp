#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_PlayerAdjustFavorFromEmbassies.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/PlayerAdjustFavorFromEmbassies.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dd5c0
const char * PlayerAdjustFavorFromEmbassies::GetTypeName() { return "EFFECT_PLAYER_ADJUST_FAVOR_FROM_EMBASSIES"; }

// Linux XP2 RVA 0x23dd5d0
void PlayerAdjustFavorFromEmbassies::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23dd5e0
bool PlayerAdjustFavorFromEmbassies::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23dd660
bool PlayerAdjustFavorFromEmbassies::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeFavorPerEmbassy(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23dd680
bool PlayerAdjustFavorFromEmbassies::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeFavorPerEmbassy(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>> autoregPlayerAdjustFavorFromEmbassies;
}
