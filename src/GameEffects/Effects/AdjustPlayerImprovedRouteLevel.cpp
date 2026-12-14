#include "GameEffects/Effects/AdjustPlayerImprovedRouteLevel.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Trade.hpp"
#include "FixedPointT.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234ebd0
const char* AdjustPlayerImprovedRouteLevel::GetTypeName() { return "EFFECT_ADJUST_PLAYER_IMPROVED_ROUTE_LEVEL"; }

// Linux XP2 RVA 0x234ebe0
void AdjustPlayerImprovedRouteLevel::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2496760
AdjustPlayerImprovedRouteLevel::AdjustPlayerImprovedRouteLevel(Simulation::Modifiers::WorldBindings& bindings) : Simulation::Modifiers::PlayerEffectAdapter(bindings) {}

// Linux XP2 RVA 0x2432100
AdjustPlayerImprovedRouteLevel::~AdjustPlayerImprovedRouteLevel() = default;

// Linux XP2 RVA 0x234ebf0
bool AdjustPlayerImprovedRouteLevel::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor arguments(definition, context);
    arguments.functions = data_.functions;
    m_iImprovedRouteLevel = FixedPointT<8>::AsInt(arguments.GetNumericValue("ImprovedRouteLevel", 0));
    return true;
}

// Linux XP2 RVA 0x234ec70
bool AdjustPlayerImprovedRouteLevel::Apply(const Player& object) {
    auto* player = data_.EditSubject(object);
    auto* state = player ? player->EditTrade() : nullptr;
    if (!state) return false;
    state->ChangeImprovedRouteLevel(m_iImprovedRouteLevel);
    return true;
}

// Linux XP2 RVA 0x234ec90
bool AdjustPlayerImprovedRouteLevel::Remove(const Player& object) {
    auto* player = data_.EditSubject(object);
    auto* state = player ? player->EditTrade() : nullptr;
    if (!state) return false;
    state->ChangeImprovedRouteLevel(-m_iImprovedRouteLevel);
    return true;
}

} // namespace GameEffects::Effects
