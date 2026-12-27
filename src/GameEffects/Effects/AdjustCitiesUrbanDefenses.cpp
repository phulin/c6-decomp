#include "FixedPointT.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameEffects/Effects/AdjustCitiesUrbanDefenses.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCitiesUrbanDefenses.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23458e0
const char * AdjustCitiesUrbanDefenses::GetTypeName() { return "EFFECT_ADJUST_CITIES_HAS_URBAN_DEFENSES"; }

// Linux XP2 RVA 0x23458f0
void AdjustCitiesUrbanDefenses::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2345900
bool AdjustCitiesUrbanDefenses::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iDefenseValue = args.GetNumericValue("DefenseValue", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2345980
bool AdjustCitiesUrbanDefenses::Apply(GameEffects::PlayerReference object) {
    object->EditCities().SetCityUrbanDefenses(m_iDefenseValue);
    return true;
}

// Linux XP2 RVA 0x23459a0
bool AdjustCitiesUrbanDefenses::Remove(GameEffects::PlayerReference object) {
    object->EditCities().SetCityUrbanDefenses(!m_iDefenseValue);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCitiesUrbanDefenses.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesUrbanDefenses>> autoregAdjustCitiesUrbanDefenses;
}
