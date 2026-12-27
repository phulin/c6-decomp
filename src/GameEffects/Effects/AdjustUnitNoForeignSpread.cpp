#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Religion.hpp"
#include "GameEffects/Effects/AdjustUnitNoForeignSpread.hpp"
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
#include "au/GameEffects/Effects/AdjustUnitNoForeignSpread.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359c30
const char * AdjustUnitNoForeignSpread::GetTypeName() { return "EFFECT_ADJUST_UNIT_NO_FOREIGN_SPREAD"; }

// Linux XP2 RVA 0x2359c40
void AdjustUnitNoForeignSpread::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2359c50
bool AdjustUnitNoForeignSpread::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_NoSpread = args.GetBooleanValue("NoSpread", false);
    return true;
}

// Linux XP2 RVA 0x2359cb0
bool AdjustUnitNoForeignSpread::Apply(GameEffects::UnitReference object) {
    object->EditReligion().SetNoForeignSpread(m_NoSpread);
    return true;
}

// Linux XP2 RVA 0x2359cd0
bool AdjustUnitNoForeignSpread::Remove(GameEffects::UnitReference object) {
    object->EditReligion().SetNoForeignSpread(!m_NoSpread);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitNoForeignSpread.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoForeignSpread>> autoregAdjustUnitNoForeignSpread;
}
