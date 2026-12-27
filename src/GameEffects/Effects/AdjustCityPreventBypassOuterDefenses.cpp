#include "GameEffects/Effects/AdjustCityPreventBypassOuterDefenses.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityPreventBypassOuterDefenses.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cf200
const char * AdjustCityPreventBypassOuterDefenses::GetTypeName() { return "EFFECT_ADJUST_CITY_PREVENT_BYPASS_OUTER_DEFENSES"; }

// Linux XP2 RVA 0x23cf210
void AdjustCityPreventBypassOuterDefenses::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cf220
bool AdjustCityPreventBypassOuterDefenses::Initialize(const GameEffects::EffectParameters &) { return true; }

// Linux XP2 RVA 0x23cf230
bool AdjustCityPreventBypassOuterDefenses::Apply(GameEffects::CityReference object) {
    object->SetPreventBypassOuterDefenses();
    return true;
}

// Linux XP2 RVA 0x23cf240
bool AdjustCityPreventBypassOuterDefenses::Remove(GameEffects::CityReference object) {
    object->RemovePreventBypassOuterDefenses();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityPreventBypassOuterDefenses.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>> autoregAdjustCityPreventBypassOuterDefenses;
}
