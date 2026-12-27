#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustCultureBombConvertsCity.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCultureBombConvertsCity.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2349db0
const char * AdjustCultureBombConvertsCity::GetTypeName() { return "EFFECT_ADJUST_CULTURE_BOMB_CONVERTS_CITY"; }

// Linux XP2 RVA 0x2349dc0
void AdjustCultureBombConvertsCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2349e40
bool AdjustCultureBombConvertsCity::Apply(GameEffects::PlayerReference object) {
    object->EditCulture().SetCultureBombConvertsCity(m_bConvertsCity);
    return true;
}

// Linux XP2 RVA 0x2349e60
bool AdjustCultureBombConvertsCity::Remove(GameEffects::PlayerReference object) {
    object->EditCulture().SetCultureBombConvertsCity(!m_bConvertsCity);
    return true;
}

// Linux XP2 RVA 0x2349dd0
bool AdjustCultureBombConvertsCity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bConvertsCity = args.GetBooleanValue("ConvertsCity", true);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCultureBombConvertsCity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity>> autoregAdjustCultureBombConvertsCity;
}
