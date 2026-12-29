#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerWMDCount.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMD.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMD.auto.inl"

// Linux XP2 RVA 0x2352510
bool GameEffects::Effects::AdjustPlayerWMDCount::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23523d0
const char * AdjustPlayerWMDCount::GetTypeName() { return "EFFECT_ADJUST_PLAYER_WMD_COUNT"; }

// Linux XP2 RVA 0x23523e0
void AdjustPlayerWMDCount::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23523f0
bool AdjustPlayerWMDCount::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eType = GameCore::WMDTypes(args.GetDefinitionIndex(
        "Type", GameCore::Definitions::GetWMDDefinitions(), UINT32_MAX));
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23524b0
bool AdjustPlayerWMDCount::Apply(GameCore::Player::Instance * player) {
    player->EditWMDs().ChangeWeaponCount(m_eType, m_iAmount);
    GameCore::Context::Globals::GetGame()->GetSignals().OnWMDBuilt.Dispatch(player, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2352500
bool AdjustPlayerWMDCount::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount>> autoregAdjustPlayerWMDCount;
}
