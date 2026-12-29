#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustUnitPillageImprovementModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitPillageImprovementModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a9800
const char * AdjustUnitPillageImprovementModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_PILLAGE_IMPROVEMENT_MODIFIER"; }

// Linux XP2 RVA 0x23a9810
void AdjustUnitPillageImprovementModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a9820
bool AdjustUnitPillageImprovementModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    if (m_Amount < 10) m_Amount = static_cast<int>(100u * m_Amount - 100u);
    return true;
}

// Linux XP2 RVA 0x23a98b0
bool AdjustUnitPillageImprovementModifier::Apply(GameEffects::PlayerReference object) {
    object->ChangePillageImprovementModifiers(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a98d0
bool AdjustUnitPillageImprovementModifier::Remove(GameEffects::PlayerReference object) {
    object->ChangePillageImprovementModifiers(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier>> autoregAdjustUnitPillageImprovementModifier;
}
