#include "auto/GameCore/Game/Climate/Manager.inl"
#include "auto/TrackedValue.inl"
#include "auto/GameCore/GameSummary/Repository.inl"
#include "GameCore/Player/Congress.inl"
#include "GameCore/Player/InstanceID.inl"
#include "GameCore/Player/Instance.inl"
#include "auto/GameCore/GameSummary/Instance.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/GameSummary/XP2PlayerDataProvider.hpp"

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2dd1800
void XP2PlayerDataProvider::CollectPlayerTurnData(GameCore::Player::Instance & player, int turn) {
    auto& gameSummary = GetGameSummary();
    auto& repository = gameSummary.EditRepository();
    const auto iD = player.GetID();
    const auto playerObjectId = gameSummary.GetPlayerObjectId(iD);
    const auto diplomaticFavor = GameCore::Player::Congress::Get(iD).GetDiplomaticFavor();
    auto& value = GameCore::Game::Climate::Manager::Get();
    const auto playerCO2Footprint = value.GetPlayerCO2Footprint(iD, false);
    repository.SetDataSetValue("Favor", playerObjectId, turn, diplomaticFavor);
    repository.SetDataSetValue("ScienceVP", playerObjectId, turn, player.GetStats().GetScienceVictoryPoints().AsInt());
    repository.SetDataSetValue("DiploVP", playerObjectId, turn, player.GetStats().GetDiplomaticVictoryPoints().Value().AsInt());
    repository.SetDataSetValue("CO2", playerObjectId, turn, playerCO2Footprint);
}

} // namespace GameCore::GameSummary
