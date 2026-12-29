#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustReligionAmenitiesForMinimumFollowers.h"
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
#include "au/GameEffects/Effects/AdjustReligionAmenitiesForMinimumFollowers.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d64f0
const char * AdjustReligionAmenitiesForMinimumFollowers::GetTypeName() { return "EFFECT_ADJUST_RELIGION_AMENITIES_FOR_MINIMUM_FOLLOWERS"; }

// Linux XP2 RVA 0x23d6500
void AdjustReligionAmenitiesForMinimumFollowers::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d6510
bool AdjustReligionAmenitiesForMinimumFollowers::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amenities = args.GetNumericValue("Amenities", 0).AsInt();
    m_Followers = args.GetNumericValue("Followers", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers>> autoregAdjustReligionAmenitiesForMinimumFollowers;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d65e0
bool AdjustReligionAmenitiesForMinimumFollowers::Apply(GameEffects::CityReference object) {
    object->EditGrowth().ChangeAmenitiesFromReligionAmenitiesFollowers(m_Amenities);
    object->EditGrowth().ChangeAmenitiesFromReligionMinimumFollowers(m_Followers);
    return true;
}

// Linux XP2 RVA 0x23d6620
bool AdjustReligionAmenitiesForMinimumFollowers::Remove(GameEffects::CityReference object) {
    object->EditGrowth().ChangeAmenitiesFromReligionAmenitiesFollowers(-m_Amenities);
    object->EditGrowth().ChangeAmenitiesFromReligionMinimumFollowers(-m_Followers);
    return true;
}

} // namespace GameEffects::Effects
