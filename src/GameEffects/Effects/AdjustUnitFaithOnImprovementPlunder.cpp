#include "FixedPointT.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Religion.hpp"
#include "GameEffects/Effects/AdjustUnitFaithOnImprovementPlunder.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitFaithOnImprovementPlunder.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>> autoregAdjustUnitFaithOnImprovementPlunder;
}
