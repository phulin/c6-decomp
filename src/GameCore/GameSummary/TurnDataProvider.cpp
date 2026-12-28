#include "GameCore/Player/Instance.hpp"
#include "GameCore/GameSummary/TurnDataProvider.hpp"

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2d34910
bool TurnDataProvider::Initialize(GameCore::Game::Instance & game) {
    return true;
}

// Linux XP2 RVA 0x2d34580
bool TurnDataProvider::IsValidPlayer(const GameCore::Player::Instance & player) const {
    const auto includeMajors = IncludeMajors();
    IncludeMinors();
    const auto includeTrivial = IncludeTrivial();
    const auto major = player.IsMajor();
    const auto minor = player.IsMinor();
    if ((includeMajors & major) == 0) {
        if ((includeMajors & major) == 0) return !(((major | (!includeTrivial)) | minor));
        return true;
    }
    return true;
}

} // namespace GameCore::GameSummary
