#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustReligionBuildingDiscount.h"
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
#include "au/GameEffects/Effects/AdjustReligionBuildingDiscount.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23537a0
const char * AdjustReligionBuildingDiscount::GetTypeName() { return "EFFECT_ADJUST_RELIGION_BUILDING_DISCOUNT"; }

// Linux XP2 RVA 0x23537b0
void AdjustReligionBuildingDiscount::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23537c0
bool AdjustReligionBuildingDiscount::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iDiscount = args.GetNumericValue("Discount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2353840
bool AdjustReligionBuildingDiscount::Apply(GameEffects::PlayerReference object) {
    object->EditReligion().ChangeReligionBuildingDiscount(m_iDiscount);
    return true;
}

// Linux XP2 RVA 0x2353860
bool AdjustReligionBuildingDiscount::Remove(GameEffects::PlayerReference object) {
    object->EditReligion().ChangeReligionBuildingDiscount(static_cast<int>(0u - m_iDiscount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount>> autoregAdjustReligionBuildingDiscount;
}
