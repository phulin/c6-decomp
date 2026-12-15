#include "GameEffects/Effects/Stats.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2604150
AdjustPlayerScienceVPPerTurn::AdjustPlayerScienceVPPerTurn() = default;

// Linux XP2 RVA 0x23d4c80
bool AdjustPlayerScienceVPPerTurn::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_xAmount = GameCore::FixedPoint::FromRaw(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d4d10
bool AdjustPlayerScienceVPPerTurn::Apply(PlayerReference player) {
    auto* stats = player->EditStats();
    if (!stats) return false;
    stats->ChangeScienceVictoryPointsPerTurn(m_xAmount.raw);
    return true;
}

// Linux XP2 RVA 0x23d4d50
bool AdjustPlayerScienceVPPerTurn::Remove(PlayerReference player) {
    auto* stats = player->EditStats();
    if (!stats) return false;
    stats->ChangeScienceVictoryPointsPerTurn((-m_xAmount).raw);
    return true;
}

// Linux XP2 RVA 0x23d4c60
const char* AdjustPlayerScienceVPPerTurn::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SCIENCE_VICTORY_POINTS_PER_TURN"; }

// Linux XP2 RVA 0x23d4c70
void AdjustPlayerScienceVPPerTurn::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
