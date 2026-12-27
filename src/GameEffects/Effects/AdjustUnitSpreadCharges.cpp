#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustUnitSpreadCharges.hpp"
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
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitSpreadCharges.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges>> autoregAdjustUnitSpreadCharges;
}
