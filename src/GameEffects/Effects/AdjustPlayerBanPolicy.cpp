#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerBanPolicy.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerBanPolicy.cpp.h"

// Linux XP2 RVA 0x23d2af0
bool GameEffects::Effects::AdjustPlayerBanPolicy::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d2a20
const char * AdjustPlayerBanPolicy::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BAN_POLICY"; }

// Linux XP2 RVA 0x23d2a30
void AdjustPlayerBanPolicy::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d2a40
bool AdjustPlayerBanPolicy::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_ePolicy = GameCore::PolicyTypes(
        args.GetDefinitionIndex("PolicyType", GameCore::Definitions::GetPolicyDefinitions(), -1));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerBanPolicy.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanPolicy>> autoregAdjustPlayerBanPolicy;
}
