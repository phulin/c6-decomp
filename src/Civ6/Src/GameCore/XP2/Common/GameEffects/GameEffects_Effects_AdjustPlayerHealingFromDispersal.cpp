#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerHealingFromDispersal.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerHealingFromDispersal.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d3c60
const char * AdjustPlayerHealingFromDispersal::GetTypeName() { return "EFFECT_ADJUST_PLAYER_HEALING_FROM_DISPERSAL"; }

// Linux XP2 RVA 0x23d3c70
void AdjustPlayerHealingFromDispersal::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d3c80
bool AdjustPlayerHealingFromDispersal::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d3d20
bool AdjustPlayerHealingFromDispersal::Remove(GameEffects::PlayerReference object) {
    object->ChangeHealingFromDispersal(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x23d3d00
bool AdjustPlayerHealingFromDispersal::Apply(GameEffects::PlayerReference object) {
    object->ChangeHealingFromDispersal(m_Amount);
    return false;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal>> autoregAdjustPlayerHealingFromDispersal;
}
