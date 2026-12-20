#include "GameEffects/Objects/TradeRoute.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23f07a0
GameCore::Game::Instance * TradeRoute::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23f07c0
const GameCore::Game::Instance * TradeRoute::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23f0640
bool GameEffects::Objects::TradeRoute::IsTemporary() const { return false; }
