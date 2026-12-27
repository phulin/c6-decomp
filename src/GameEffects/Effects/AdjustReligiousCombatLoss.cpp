#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustReligiousCombatLoss.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustReligiousCombatLoss.cpp.h"

// Linux XP2 RVA 0x2353aa0
bool GameEffects::Effects::AdjustReligiousCombatLoss::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2353980
const char * AdjustReligiousCombatLoss::GetTypeName() { return "EFFECT_ADJUST_RELIGIOUS_COMBAT_LOSS"; }

// Linux XP2 RVA 0x2353990
void AdjustReligiousCombatLoss::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23539a0
bool AdjustReligiousCombatLoss::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iReductionPercent = args.GetNumericValue("ReductionPercent", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2353a20
bool AdjustReligiousCombatLoss::Apply(GameEffects::BeliefReference object) {
    auto  c6b17 = object; auto& beliefType = std::get<0>(c6b17); (void)beliefType; auto& source = std::get<1>(c6b17); (void)source;
    auto  c6b18 = source; auto& player = std::get<0>(c6b18); (void)player; auto& religionType = std::get<1>(c6b18); (void)religionType;
    (void)beliefType;
    (void)religionType;
    GameCore::Context::Globals::GetPlayer(player)
        .EditReligion()
        .ChangeCombatLoss(-m_iReductionPercent);
    return true;
}

// Linux XP2 RVA 0x2353a60
bool AdjustReligiousCombatLoss::Remove(GameEffects::BeliefReference object) {
    auto  c6b19 = object; auto& beliefType = std::get<0>(c6b19); (void)beliefType; auto& source = std::get<1>(c6b19); (void)source;
    auto  c6b20 = source; auto& player = std::get<0>(c6b20); (void)player; auto& religionType = std::get<1>(c6b20); (void)religionType;
    (void)beliefType;
    (void)religionType;
    GameCore::Context::Globals::GetPlayer(player)
        .EditReligion()
        .ChangeCombatLoss(m_iReductionPercent);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustReligiousCombatLoss.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss>> autoregAdjustReligiousCombatLoss;
}
