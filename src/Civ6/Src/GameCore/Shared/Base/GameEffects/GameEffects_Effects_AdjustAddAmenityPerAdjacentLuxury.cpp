#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustAddAmenityPerAdjacentLuxury.h"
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
#include "au/GameEffects/Effects/AdjustAddAmenityPerAdjacentLuxury.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2344830
const char * AdjustAddAmenityPerAdjacentLuxury::GetTypeName() { return "EFFECT_ADJUST_ADD_AMENITY_PER_ADJACENT_LUXURY"; }

// Linux XP2 RVA 0x2344840
void AdjustAddAmenityPerAdjacentLuxury::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2344850
bool AdjustAddAmenityPerAdjacentLuxury::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_AddAmenity = args.GetBooleanValue("AddAmenity", false);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury>> autoregAdjustAddAmenityPerAdjacentLuxury;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23448b0
bool AdjustAddAmenityPerAdjacentLuxury::Apply(GameEffects::CityReference object) {
    const bool addAmenity = m_AddAmenity;
    auto& growth = object->EditGrowth();
    if (addAmenity) growth.ChangeAddAmenityPerAdjacentLuxury(1);
    else growth.ChangeAddAmenityPerAdjacentLuxury(-1);
    return true;
}

// Linux XP2 RVA 0x23448e0
bool AdjustAddAmenityPerAdjacentLuxury::Remove(GameEffects::CityReference object) {
    const bool addAmenity = m_AddAmenity;
    auto& growth = object->EditGrowth();
    if (addAmenity) growth.ChangeAddAmenityPerAdjacentLuxury(-1);
    else growth.ChangeAddAmenityPerAdjacentLuxury(1);
    return true;
}

} // namespace GameEffects::Effects
