#include "GameCore/Game/History/Moment.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Instance.hpp"
#include "Localization/String.hpp"

// Linux XP2 RVA 0x29dfd80
void GameCore::Game::History::Moment::SetHasEverBeenCommemorated(bool bEverCommemorated) {
    this->m_bHasEverBeenCommemorated = bEverCommemorated;
}
