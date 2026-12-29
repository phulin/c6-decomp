#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitSpreadCharges.h"
#include "au/GameEffects/Effects/UnitModifiers.cpp.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitSpreadCharges.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235b650
void AdjustUnitSpreadCharges::AttachModifier(int) {
    auto* owner = m_Owner->QueryInterface<GameEffects::IPlayerInterface>();
    if (owner)
        owner->EditPlayer()->EditUnits().ChangeExtraSpreadCharges(m_Amount);
}

// Linux XP2 RVA 0x235b680
void AdjustUnitSpreadCharges::DetachModifier(int) {
    auto* owner = m_Owner->QueryInterface<GameEffects::IPlayerInterface>();
    if (owner)
        owner->EditPlayer()->EditUnits().ChangeExtraSpreadCharges(-m_Amount);
}

// Linux XP2 RVA 0x235b560
const char * AdjustUnitSpreadCharges::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPREAD_CHARGES"; }

// Linux XP2 RVA 0x235b570
void AdjustUnitSpreadCharges::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235b580
bool AdjustUnitSpreadCharges::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Owner = parameters.Owner;
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges>> autoregAdjustUnitSpreadCharges;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235b6c0
bool AdjustUnitSpreadCharges::Apply(GameEffects::UnitReference object) {
    if (object->GetReligion().GetSpreadCharges() <= 0) return true;
    object->EditReligion().ChangeSpreadCharges(m_Amount);
    return true;
}

// Linux XP2 RVA 0x235b700
bool AdjustUnitSpreadCharges::Remove(GameEffects::UnitReference object) {
    if (object->GetReligion().GetSpreadCharges() <= 0) return true;
    object->EditReligion().ChangeSpreadCharges(-m_Amount);
    if (object->GetReligion().GetSpreadCharges() == 0)
        GameCore::Unit::Manager::Edit().Kill(object, true, GameCore::PlayerTypes::NO_PLAYER);
    return true;
}

} // namespace GameEffects::Effects
