#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustUnitPillageDistrictModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitPillageDistrictModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a96c0
const char * AdjustUnitPillageDistrictModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_PILLAGE_DISTRICT_MODIFIER"; }

// Linux XP2 RVA 0x23a96d0
void AdjustUnitPillageDistrictModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a96e0
bool AdjustUnitPillageDistrictModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Owner = parameters.Owner;
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    if (m_Amount < 10) m_Amount = static_cast<int>(100u * m_Amount - 100u);
    return true;
}

// Linux XP2 RVA 0x23a97c0
bool AdjustUnitPillageDistrictModifier::Apply(GameEffects::PlayerReference object) {
    object->ChangePillageDistrictModifiers(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a97e0
bool AdjustUnitPillageDistrictModifier::Remove(GameEffects::PlayerReference object) {
    object->ChangePillageDistrictModifiers(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier>> autoregAdjustUnitPillageDistrictModifier;
}
