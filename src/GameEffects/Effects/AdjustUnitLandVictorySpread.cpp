#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Religion.hpp"
#include "GameEffects/Effects/AdjustUnitLandVictorySpread.hpp"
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
#include "au/GameEffects/Effects/AdjustUnitLandVictorySpread.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359460
const char * AdjustUnitLandVictorySpread::GetTypeName() { return "EFFECT_ADJUST_UNIT_LAND_VICTORY_SPREAD"; }

// Linux XP2 RVA 0x2359470
void AdjustUnitLandVictorySpread::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2359480
bool AdjustUnitLandVictorySpread::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bLandVictorySpread = args.GetBooleanValue("LandVictorySpread", false);
    return true;
}

// Linux XP2 RVA 0x23594e0
bool AdjustUnitLandVictorySpread::Apply(GameEffects::UnitReference object) {
    object->EditReligion().AddLandVictorySpread();
    return true;
}

// Linux XP2 RVA 0x2359500
bool AdjustUnitLandVictorySpread::Remove(GameEffects::UnitReference object) {
    object->EditReligion().RemoveLandVictorySpread();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitLandVictorySpread.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitLandVictorySpread>> autoregAdjustUnitLandVictorySpread;
}
