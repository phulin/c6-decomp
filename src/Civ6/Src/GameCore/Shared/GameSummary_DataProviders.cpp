#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Shared/GameSummary_DataProviders.h"

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2d34580
bool TurnDataProvider::IsValidPlayer(const GameCore::Player::Instance & player) const {
    const bool includeMajors = IncludeMajors();
    const bool includeMinors = IncludeMinors();
    const bool includeTrivial = IncludeTrivial();

    const bool isMajor = player.IsMajor();
    const bool isMinor = player.IsMinor();

    if ((includeMajors && isMajor) ||
        (includeMinors && isMinor) ||
        (includeTrivial && !isMajor && !isMinor)) {
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d345f0
bool TurnDataProvider::IsValidPlayer(GameCore::PlayerTypes ePlayer) const {
    if (ePlayer == static_cast<GameCore::PlayerTypes>(-1)) return false;
    auto* game = GameCore::Context::Globals::GetGame();
    if (game) {
        auto* validPlayer = game->GetPlayerManager().GetValidPlayer(ePlayer);
        if (validPlayer) return IsValidPlayer(*validPlayer);
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2d34640
int TurnDataProvider::GetCurrentGameTurn() const {
    auto* game = GameCore::Context::Globals::GetGame();
    if (game) return game->GetCurrentGameTurn();
    return -1;
}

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
