#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustNoFreshWaterHousing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "au/GameEffects/Effects/CityModifiers.cpp.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustNoFreshWaterHousing.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234dd30
const char * AdjustNoFreshWaterHousing::GetTypeName() { return "EFFECT_ADJUST_NO_FRESH_WATER_HOUSING"; }

// Linux XP2 RVA 0x234dd40
void AdjustNoFreshWaterHousing::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234dd50
bool AdjustNoFreshWaterHousing::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_NoHousing = args.GetBooleanValue("NoHousing", false);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing>> autoregAdjustNoFreshWaterHousing;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234ddb0
bool AdjustNoFreshWaterHousing::Apply(GameEffects::CityReference object) {
    const bool noHousing = m_NoHousing;
    auto& growth = object->EditGrowth();
    if (noHousing) growth.ChangeNoFreshWaterHousing(1);
    else growth.ChangeNoFreshWaterHousing(-1);
    return true;
}

// Linux XP2 RVA 0x234dde0
bool AdjustNoFreshWaterHousing::Remove(GameEffects::CityReference object) {
    const bool noHousing = m_NoHousing;
    auto& growth = object->EditGrowth();
    if (noHousing) growth.ChangeNoFreshWaterHousing(-1);
    else growth.ChangeNoFreshWaterHousing(1);
    return true;
}

} // namespace GameEffects::Effects
