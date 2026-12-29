#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustHealCharges.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustHealCharges.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234d540
const char * AdjustHealCharges::GetTypeName() { return "EFFECT_ADJUST_HEAL_CHARGES"; }

// Linux XP2 RVA 0x234d550
void AdjustHealCharges::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234d560
bool AdjustHealCharges::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234d5e0
bool AdjustHealCharges::Apply(GameEffects::UnitReference object) {
    object->EditReligion().ChangeReligiousHealCharges(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234d600
bool AdjustHealCharges::Remove(GameEffects::UnitReference object) {
    object->EditReligion().ChangeReligiousHealCharges(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustHealCharges>> autoregAdjustHealCharges;
}
