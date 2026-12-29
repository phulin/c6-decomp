#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustReligiousCombatLoss.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss>> autoregAdjustReligiousCombatLoss;
}
