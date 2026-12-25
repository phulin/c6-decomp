#pragma once

// How a policy's orders are put to the game.

#include <utility>
#include <vector>

#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Commands/Types/TypeHash.hpp"
#include "GameCore/City/Operations/Request.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Operations/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"

namespace GameCore::City { class BuildQueue; class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }

namespace Play {

namespace CityCommands = GameCore::City::Commands::Types;
namespace PlayerOperations = GameCore::Player::Operations::Types;
namespace UnitCommands = GameCore::Unit::Commands::Types;

// Names of the values in an order, as GameCore hashes them.
enum Key : unsigned {
    X = 0x53777b05u,
    Y = 0x4a6c4a44u,
    X1 = 0x24704b93u,
    Y1 = 0x3d6b7ad2u,
    IMPROVEMENT = 0xcbcb6fb5u,
    PROMOTION = 0xc8b78a39u,
    BUILDING = 0xb5361112u,
    UNIT = 0x8ec26d13u,
    YIELD = 0x2b8aba02u,
    TECH = 0x14b7f8a8u,
    CIVIC = 0xa60f82f4u,
    BELIEF = 0xa44b2907u,
    PLAYER = 0x0483191cu,
    PLAYER_TWO = 0x6f25158bu,
    PERSON = 0x385fc342u,
    GOVERNOR = 0xaf5e1625u,
    GOVERNOR_PROMOTION = 0x6d4bd4eau,
    CITY = 0xe5f2cf9bu,
    COMMEMORATION = 0x6a475e64u,
};
using Values = std::vector<std::pair<Key, int>>;

// The hash of BELIEF_CLASS_PANTHEON.
constexpr unsigned PANTHEON = 0x7fa7256eu;

::Data::TypedVariantMap Settings(const Values& values);

// Fills in the request. Returns whether the unit can carry it out now.
bool MakeOrder(const GameCore::Unit::Instance& unit, ::GameCore::Unit::Operations::Types::TypeHash type, const Values& values,
               GameCore::Unit::Operations::Request& request);

// Whether the city can build this now. The game's own test has two halves: what
// the player may see, and what can start.
bool CanBuild(const GameCore::City::BuildQueue& queue, const GameCore::City::Operations::Request& request);

void Operate(GameCore::Player::Instance& player, PlayerOperations::TypeHash type, const Values& values);

GameCore::Player::ComponentID CityName(const GameCore::Player::Instance& player, const GameCore::City::Instance& city);

} // namespace Play
