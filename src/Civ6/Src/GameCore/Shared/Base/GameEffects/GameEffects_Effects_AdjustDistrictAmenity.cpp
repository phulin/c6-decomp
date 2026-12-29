#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustDistrictAmenity.h"
#include "au/GameEffects/Effects/DistrictModifiers.cpp.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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
#include "au/GameEffects/Effects/AdjustDistrictAmenity.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234a1a0
const char * AdjustDistrictAmenity::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_AMENITY"; }

// Linux XP2 RVA 0x234a1b0
void AdjustDistrictAmenity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234a1c0
bool AdjustDistrictAmenity::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAmenity>> autoregAdjustDistrictAmenity;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234a240
bool AdjustDistrictAmenity::Apply(GameEffects::DistrictReference object) {
    object->EditCity()->EditGrowth().ChangeAmenitiesFromDistricts(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234a270
bool AdjustDistrictAmenity::Remove(GameEffects::DistrictReference object) {
    object->EditCity()->EditGrowth().ChangeAmenitiesFromDistricts(-m_Amount);
    return true;
}

} // namespace GameEffects::Effects
