#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definitions/Functions.hpp"

namespace GameCore::Rules::Players::Shared {

// Linux XP2 RVA 0x26ae6b0
Instance::Instance() = default;

} // namespace GameCore::Rules::Players::Shared

namespace GameCore::Rules::Players::Shared {

// Linux XP2 RVA 0x26ae6c0
bool Instance::AreOnSameTeam(PlayerTypes first, PlayerTypes second) {
    const auto& players = Player::Manager::Get();
    const auto* a = players.GetValidPlayer(first);
    const auto* b = players.GetValidPlayer(second);
    if (!a || !b) return false;
    if (first == second) return true;
    const auto teamA = a->GetTeam();
    const auto teamB = b->GetTeam();
    return teamA != TeamTypes::NO_TEAM && teamB != TeamTypes::NO_TEAM && teamA == teamB;
}

} // namespace GameCore::Rules::Players::Shared
