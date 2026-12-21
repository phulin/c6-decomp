#include "GameCore/Game/PlayerRandomDamageArray.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Types/Vector.inl"

#include <cstring>

namespace GameCore::Game {

// Linux XP2 RVA 0x2a12df0
void PlayerRandomDamageArray::SendSignal(GameCore::RandomEventTypes eRandomEvent) {
    GameCore::Context::Globals::GetGame()->GetSignals().OnRandomEventDamage.Dispatch(eRandomEvent, *this);
    for (GameCore::PlayerTypes player : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerHitByRandomEvent.Dispatch(
            eRandomEvent, player, GetAffectedTilesCount(player), GetKilledPopCount(player), GetKilledUnitsCount(player));
    }
}

// Linux XP2 RVA 0x2a12ee0
int PlayerRandomDamageArray::GetAffectedTilesCount(GameCore::PlayerTypes iPlayer) const {
    if (static_cast<unsigned int>(iPlayer) > 63u) return 0;
    return vValues[static_cast<std::size_t>(iPlayer)][0] + vValues[static_cast<std::size_t>(iPlayer)][1] + vValues[static_cast<std::size_t>(iPlayer)][4] + vValues[static_cast<std::size_t>(iPlayer)][5]
        + vValues[static_cast<std::size_t>(iPlayer)][2] + vValues[static_cast<std::size_t>(iPlayer)][11] + vValues[static_cast<std::size_t>(iPlayer)][15] + vValues[static_cast<std::size_t>(iPlayer)][2]
        + vValues[static_cast<std::size_t>(iPlayer)][17];
}

// Linux XP2 RVA 0x2a12ff0
int PlayerRandomDamageArray::GetKilledPopCount(GameCore::PlayerTypes iPlayer) const {
    if (static_cast<unsigned int>(iPlayer) > 63u) return 0;
    return vValues[static_cast<std::size_t>(iPlayer)][6];
}

// Linux XP2 RVA 0x2a13020
int PlayerRandomDamageArray::GetKilledUnitsCount(GameCore::PlayerTypes iPlayer) const {
    if (static_cast<unsigned int>(iPlayer) > 63u) return 0;
    return vValues[static_cast<std::size_t>(iPlayer)][8] + vValues[static_cast<std::size_t>(iPlayer)][9] + vValues[static_cast<std::size_t>(iPlayer)][7] + vValues[static_cast<std::size_t>(iPlayer)][16];
}

// Linux XP2 RVA 0x2a130b0
void PlayerRandomDamageArray::AdjustFertility(GameCore::PlayerTypes iPlayer, int amount) {
    if (static_cast<unsigned int>(iPlayer) > 63u) return;
    vValues[static_cast<std::size_t>(iPlayer)][13] += amount;
}

// Linux XP2 RVA 0x2a130e0
int PlayerRandomDamageArray::GetFertilityAdded(GameCore::PlayerTypes iPlayer) const {
    if (static_cast<unsigned int>(iPlayer) > 63u) return 0;
    return vValues[static_cast<std::size_t>(iPlayer)][13];
}

// Linux XP2 RVA 0x2a13110
const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & PlayerRandomDamageArray::GetDistrictsPillaged() const {
    return m_DistrictsPillaged;
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x2a12d70
PlayerRandomDamageArray::PlayerRandomDamageArray() {
    auto row = vValues.begin();
    auto lastRow = vValues.end();
    while (row != lastRow) {
        auto* first = row->begin();
        auto* last = row->end();
        if (first != last)
            std::memset(first, 0, static_cast<std::size_t>((last - first) * sizeof(*first)));
        ++row;
    }
}

} // namespace GameCore::Game
