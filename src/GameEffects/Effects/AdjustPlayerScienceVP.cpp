#include "GameEffects/Effects/AdjustPlayerScienceVP.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Stats.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d4b30
const char* AdjustPlayerScienceVP::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SCIENCE_VICTORY_POINTS"; }

// Linux XP2 RVA 0x23d4b40
void AdjustPlayerScienceVP::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d4b50
bool AdjustPlayerScienceVP::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    amount_q8 = args.GetNumericValue("Amount", 0);
    return true;
}

// Linux XP2 RVA 0x23d4be0
bool AdjustPlayerScienceVP::Apply(const Player& subject) {
    auto* player = data_.EditSubject(subject);
    auto* stats = player ? player->EditStats() : nullptr;
    if (!stats) return false;
    stats->ChangeScienceVictoryPoints(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23d4c20
bool AdjustPlayerScienceVP::Remove(const Player& subject) {
    auto* player = data_.EditSubject(subject);
    auto* stats = player ? player->EditStats() : nullptr;
    if (!stats) return false;
    stats->ChangeScienceVictoryPoints(std::int32_t(0u - amount_q8));
    return true;
}

// Linux XP2 RVA 0x2437fc0
AdjustPlayerScienceVP::~AdjustPlayerScienceVP() = default;

// Linux XP2 RVA 0x2603bb0
AdjustPlayerScienceVP::AdjustPlayerScienceVP(Simulation::Modifiers::WorldBindings& bindings)
    : Simulation::Modifiers::PlayerEffectAdapter(bindings) {}

} // namespace GameEffects::Effects
