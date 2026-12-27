#include "FixedPointT.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Religion.hpp"
#include "GameEffects/Effects/AdjustUnitFaithOnDistrictPlunder.hpp"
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
#include "au/GameEffects/Effects/AdjustUnitFaithOnDistrictPlunder.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a9430
const char * AdjustUnitFaithOnDistrictPlunder::GetTypeName() { return "EFFECT_ADJUST_UNIT_FAITH_ON_DISTRICT_PLUNDER"; }

// Linux XP2 RVA 0x23a9440
void AdjustUnitFaithOnDistrictPlunder::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a9450
bool AdjustUnitFaithOnDistrictPlunder::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a94d0
bool AdjustUnitFaithOnDistrictPlunder::Apply(GameEffects::UnitReference object) {
    object->EditReligion().ChangeDistrictFaithOnPlunder(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a94f0
bool AdjustUnitFaithOnDistrictPlunder::Remove(GameEffects::UnitReference object) {
    object->EditReligion().ChangeDistrictFaithOnPlunder(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitFaithOnDistrictPlunder.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder>> autoregAdjustUnitFaithOnDistrictPlunder;
}
