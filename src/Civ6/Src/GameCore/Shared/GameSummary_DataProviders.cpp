#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_DataProviders.h"

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2d34640
int TurnDataProvider::GetCurrentGameTurn() const {
    auto* game = GameCore::Context::Globals::GetGame();
    if (game) return game->GetCurrentGameTurn();
    return -1;
}

// Linux XP2 RVA 0x2d34910
bool TurnDataProvider::Initialize(GameCore::Game::Instance & game) {
    return true;
}

// Linux XP2 RVA 0x2d345f0
bool TurnDataProvider::IsValidPlayer(GameCore::PlayerTypes ePlayer) const {
    if (ePlayer != static_cast<GameCore::PlayerTypes>(-1)) {
        auto* game = GameCore::Context::Globals::GetGame();
        if (game) {
            auto* validPlayer = game->GetPlayerManager().GetValidPlayer(ePlayer);
            if (validPlayer) return IsValidPlayer(*validPlayer);
            return false;
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2d34580
bool TurnDataProvider::IsValidPlayer(const GameCore::Player::Instance & player) const {
    const auto includeMajors = IncludeMajors();
    IncludeMinors();
    const auto includeTrivial = IncludeTrivial();
    const auto major = player.IsMajor();
    const auto minor = player.IsMinor();
    if ((includeMajors & major) == 0 && (includeMajors & major) == 0) return !(((major | (!includeTrivial)) | minor));
    return true;
}

} // namespace GameCore::GameSummary

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2d34660
GameCore::GameSummary::Instance & TurnDataProvider::GetGameSummary() {
    return *m_GameSummary;
}

} // namespace GameCore::GameSummary

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
namespace GameCore::GameSummary {

// Windows XP2 RVA 0x5e5190
void TurnDataProvider::Track(Message::Handle&& handle) {
    m_Handles.push_back(std::move(handle));
}

} // namespace GameCore::GameSummary
#endif
