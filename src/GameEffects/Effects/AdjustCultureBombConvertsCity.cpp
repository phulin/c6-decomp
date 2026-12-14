#include "GameEffects/Effects/AdjustCultureBombConvertsCity.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Culture.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2349db0
const char* AdjustCultureBombConvertsCity::GetTypeName() { return "EFFECT_ADJUST_CULTURE_BOMB_CONVERTS_CITY"; }

// Linux XP2 RVA 0x2349dc0
void AdjustCultureBombConvertsCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2480300
AdjustCultureBombConvertsCity::AdjustCultureBombConvertsCity(Simulation::Modifiers::WorldBindings& bindings) : Simulation::Modifiers::PlayerEffectAdapter(bindings) {}

// Linux XP2 RVA 0x24317f0
AdjustCultureBombConvertsCity::~AdjustCultureBombConvertsCity() = default;

// Linux XP2 RVA 0x2349dd0
bool AdjustCultureBombConvertsCity::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor arguments(definition, context);
    arguments.functions = data_.functions;
    m_bConvertsCity = arguments.GetBooleanValue("ConvertsCity", true);
    return true;
}

// Linux XP2 RVA 0x2349e40
bool AdjustCultureBombConvertsCity::Apply(const Player& object) {
    auto* player = data_.EditSubject(object);
    auto* state = player ? player->EditCulture() : nullptr;
    if (!state) return false;
    state->SetCultureBombConvertsCity(m_bConvertsCity);
    return true;
}

// Linux XP2 RVA 0x2349e60
bool AdjustCultureBombConvertsCity::Remove(const Player& object) {
    auto* player = data_.EditSubject(object);
    auto* state = player ? player->EditCulture() : nullptr;
    if (!state) return false;
    state->SetCultureBombConvertsCity(!m_bConvertsCity);
    return true;
}

} // namespace GameEffects::Effects
