#include "FixedPointT.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Religion.hpp"
#include "GameEffects/Effects/AdjustBuildingSpreadCharges.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustBuildingSpreadCharges.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23455b0
const char * AdjustBuildingSpreadCharges::GetTypeName() { return "EFFECT_ADJUST_BUILDING_SPREAD_CHARGES"; }

// Linux XP2 RVA 0x23455c0
void AdjustBuildingSpreadCharges::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23455d0
bool AdjustBuildingSpreadCharges::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2345650
bool AdjustBuildingSpreadCharges::Apply(GameEffects::UnitReference object) {
    object->EditReligion().ChangeSpreadCharges(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2345670
bool AdjustBuildingSpreadCharges::Remove(GameEffects::UnitReference object) {
    object->EditReligion().ChangeSpreadCharges(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustBuildingSpreadCharges.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingSpreadCharges>> autoregAdjustBuildingSpreadCharges;
}
