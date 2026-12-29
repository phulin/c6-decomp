#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"

#include <cassert>

using namespace GameCore;

int main() {
    Game::Capabilities::PlayerAllowances allowances, copy;
    const PlayerTypes first{0}, second{1}, past{2};
    assert(allowances.Get(first) == AllowanceTypes::None);
    allowances.ClearTo(2, AllowanceTypes::Full);
    allowances.Set(second, AllowanceTypes::View);
    allowances.Set(past, AllowanceTypes::View);
    allowances.Set(PlayerTypes::NO_PLAYER, AllowanceTypes::Full);
    assert(allowances.Get(first) == AllowanceTypes::Full);
    assert(allowances.Get(second) == AllowanceTypes::View);
    assert(allowances.Get(past) == AllowanceTypes::None);
    assert(allowances.Get(PlayerTypes::NO_PLAYER) == AllowanceTypes::None);
    copy.ClearTo(2, AllowanceTypes::Full);
    assert(!(allowances == copy));
    copy.Set(second, AllowanceTypes::View);
    assert(allowances == copy);
    Game::Capabilities::Instance low(1), high(0x80000000u);
    const Game::Capabilities::InstanceComparator less;
    assert(low.GetType() == 1 && low < high && !(high < low));
    assert(less(low, high) && !less(low, low) && less(low, high.GetType()));
    assert(low.GetAllowance(second) == AllowanceTypes::Full);
    low.SetAllowances(&allowances);
    assert(low.GetAllowance(second) == AllowanceTypes::View);
    allowances.ClearTo(0, AllowanceTypes::View);
    assert(allowances.Get(first) == AllowanceTypes::None);

    assert(low.GetAllowance(second) == AllowanceTypes::None);
    low.SetAllowances(nullptr);
    assert(low.GetAllowance(second) == AllowanceTypes::Full);

    const Game::ArchaeologicalRecord empty;
    assert(empty.m_eType == Game::ArtifactType::NO_TYPE);
    assert(!empty.m_kActionPlot.IsValid());
    assert(empty.m_eActingPlayerID == PlayerTypes::NO_PLAYER);
    assert(empty.m_eTargetPlayerEra == EraTypes::NO_ERA);
    const Game::ArchaeologicalRecord battle(Game::ArtifactType::BATTLE_FOUGHT,
        PlotCoord(9, 11), first, EraTypes{3}, second, EraTypes{4});
    assert(battle.m_eType == Game::ArtifactType::BATTLE_FOUGHT);
    assert(battle.m_kActionPlot.x == 9 && battle.m_kActionPlot.y == 11);
    assert(battle.m_eActingPlayerID == first && battle.m_eActingPlayerEra == EraTypes{3});
    assert(battle.m_eTargetPlayerID == second && battle.m_eTargetPlayerEra == EraTypes{4});

    Game::Gossip::TurnVisibility visibility;
    assert(visibility.GetTurn() == 0);
    assert(visibility.GetViewingPlayer() == PlayerTypes::NO_PLAYER);
    assert(visibility.GetViewedPlayer() == PlayerTypes::NO_PLAYER);
    assert(visibility.GetVisibility() == -1);
    assert(visibility.GetSource() == DiplomaticVisibilitySources::NO_DIPLO_VISIBILITY_SOURCE);
    assert(visibility.GetSourceNameIndex() == -1);
    visibility.SetTurn(65543);
    visibility.SetViewingPlayer(second);
    visibility.SetViewedPlayer(PlayerTypes::BARBARIAN_PLAYER);
    visibility.SetVisibility(DiplomaticVisibilityTypes{3});
    visibility.SetSource(DiplomaticVisibilitySources{4});
    visibility.SetSourceNameIndex(123456);
    const auto snapshot = visibility;
    assert(snapshot.GetTurn() == 7);
    assert(snapshot.GetViewingPlayer() == second);
    assert(snapshot.GetViewedPlayer() == PlayerTypes::BARBARIAN_PLAYER);
    assert(snapshot.GetVisibility() == 3);
    assert(snapshot.GetSource() == DiplomaticVisibilitySources{4});
    assert(snapshot.GetSourceNameIndex() == 123456);
}
