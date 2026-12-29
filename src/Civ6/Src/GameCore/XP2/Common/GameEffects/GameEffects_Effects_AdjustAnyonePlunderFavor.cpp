#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustAnyonePlunderFavor.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustAnyonePlunderFavor.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cdb00
const char * AdjustAnyonePlunderFavor::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ANYONE_PLUNDER_FAVOR"; }

// Linux XP2 RVA 0x23cdb10
void AdjustAnyonePlunderFavor::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cdb20
bool AdjustAnyonePlunderFavor::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 1).AsInt();
    return true;
}

// Linux XP2 RVA 0x23cdbb0
bool AdjustAnyonePlunderFavor::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeAnyonePlunderFavor(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23cdbd0
bool AdjustAnyonePlunderFavor::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeAnyonePlunderFavor(static_cast<int>(0u - m_iAmount));
    return false;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyonePlunderFavor>> autoregAdjustAnyonePlunderFavor;
}
