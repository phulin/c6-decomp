#pragma once

namespace Simulation::Combat {

// Native rules and the ranged adapter bind different views of diplomacy.
// Keep the order of the queries identical, including the existing-war bypass.
template<class AtWar, class CanDeclare, class Banned>
bool CanAttackPlayer(int attacker, int defender, const AtWar& atWar, const CanDeclare& canDeclare, const Banned& banned) {
    if (attacker == -1 || defender == -1) return false;
    if (atWar(attacker, defender)) return true;
    constexpr unsigned action = 0x1b4d9d8f;
    return canDeclare(attacker, defender) && !banned(attacker, action) && !banned(defender, action);
}

} // namespace Simulation::Combat
