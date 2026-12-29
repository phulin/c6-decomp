#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCultureBombConvertsCity.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity>> autoregAdjustCultureBombConvertsCity;
}
