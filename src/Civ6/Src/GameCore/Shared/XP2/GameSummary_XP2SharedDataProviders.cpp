#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/Repository.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/XP2/GameSummary_XP2SharedDataProviders.h"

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
