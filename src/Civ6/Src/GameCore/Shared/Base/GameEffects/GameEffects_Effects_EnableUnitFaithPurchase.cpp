#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_EnableUnitFaithPurchase.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "au/GameEffects/Effects/CityModifiers.cpp.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/EnableUnitFaithPurchase.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23696b0
const char * EnableUnitFaithPurchase::GetTypeName() { return "EFFECT_ENABLE_UNIT_FAITH_PURCHASE"; }

// Linux XP2 RVA 0x23696c0
void EnableUnitFaithPurchase::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23696d0
bool EnableUnitFaithPurchase::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_szTag = args.GetStringValue("Tag", nullptr);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase>> autoregEnableUnitFaithPurchase;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23697c0
bool EnableUnitFaithPurchase::Apply(GameEffects::CityReference object) {
    object->EditGold().SetUnitFaithPurchaseByTag(m_szTag, true);
    return true;
}

// Linux XP2 RVA 0x23697f0
bool EnableUnitFaithPurchase::Remove(GameEffects::CityReference object) {
    object->EditGold().SetUnitFaithPurchaseByTag(m_szTag, false);
    return true;
}

} // namespace GameEffects::Effects
