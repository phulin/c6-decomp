#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustUnitFaithOnImprovementPlunder.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitFaithOnImprovementPlunder.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a9510
const char * AdjustUnitFaithOnImprovementPlunder::GetTypeName() { return "EFFECT_ADJUST_UNIT_FAITH_ON_IMPROVEMENT_PLUNDER"; }

// Linux XP2 RVA 0x23a9520
void AdjustUnitFaithOnImprovementPlunder::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a9530
bool AdjustUnitFaithOnImprovementPlunder::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a95b0
bool AdjustUnitFaithOnImprovementPlunder::Apply(GameEffects::UnitReference object) {
    object->EditReligion().ChangeImprovementFaithOnPlunder(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a95d0
bool AdjustUnitFaithOnImprovementPlunder::Remove(GameEffects::UnitReference object) {
    object->EditReligion().ChangeImprovementFaithOnPlunder(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>> autoregAdjustUnitFaithOnImprovementPlunder;
}
