#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerWMDCount.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerWMDCount.cpp.h"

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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerWMDCount.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWMDCount>> autoregAdjustPlayerWMDCount;
}
