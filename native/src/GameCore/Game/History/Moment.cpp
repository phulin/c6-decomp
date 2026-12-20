#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/History/CivicCompletedMomentDispatcher.hpp"
#include "GameCore/Game/History/DiplomaticVPChanged.hpp"
#include "GameCore/Game/History/EmergencyEndedMomentDispatcher.hpp"
#include "GameCore/Game/History/GameEraChangedMomentDispatcher.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/History/TechCompletedMomentDispatcher.hpp"
#include "GameCore/Game/History/WorldCongressResolutionBidSuccessful.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Instance.hpp"
#include "Localization/String.hpp"

// Linux XP2 RVA 0x29dfd80
void GameCore::Game::History::Moment::SetHasEverBeenCommemorated(bool bEverCommemorated) {
    this->m_bHasEverBeenCommemorated = bEverCommemorated;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29dfa60
Moment::Moment() = default;

} // namespace GameCore::Game::History
