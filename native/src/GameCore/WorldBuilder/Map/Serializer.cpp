#include "GameCore/WorldBuilder/Map/Serializer.hpp"
#include "GameCore/WorldBuilder/Map/Functions.hpp"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d66470
bool Serializer::ReadConfiguration(
    GameCore::WorldBuilder::IDatabasePtr pkDatabase,
    GameCore::Configuration::Game::Instance& kConfig) {
    return ReadMapConfiguration(pkDatabase, kConfig);
}

// Linux XP2 RVA 0x2d66480
bool Serializer::ReadRequiredConfiguration(
    GameCore::WorldBuilder::IDatabasePtr pkDatabase,
    GameCore::Configuration::Game::Instance& kConfig) {
    return ReadMapConfiguration(pkDatabase, kConfig);
}

} // namespace GameCore::WorldBuilder::Map
