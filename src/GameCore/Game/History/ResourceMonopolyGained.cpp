#include "GameCore/Game/History/ResourceMonopolyGained.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "au/GameCore/Game/History/ResourceMonopolyGained.cpp.h"

namespace GameCore::Game::History {





} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::ResourceMonopolyGained> autoregResourceMonopolyGained;
}
