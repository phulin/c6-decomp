#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Reconstruction/src/GameCore/Configuration/Predicates.hpp"

#include <cassert>

int main() {
    using namespace GameCore;
    namespace Config = GameCore::Configuration;
    using Config::GameModeTypes;

    Config::Player::Instance player;
    assert(player.GetID() == PlayerTypes::NO_PLAYER);

    // Exercise the decisions separately until the Civ6 map imports link.
    for (int value = -1; value <= 6; ++value) {
        const auto status = SlotStatus(value);
        assert(Config::Detail::IsParticipant(status) == (value == 1 || value == 3));
        assert(Config::Detail::IsPossibleParticipant(status) ==
               (value == 0 || value == 1 || value == 3 || value == 5));
        assert(Config::Detail::IsAvailable(status) == (value == 0 || value == 5));
    }
    for (auto mode : {0xe75806e8u, 0x0138409au, 0x07cd5e0au, 0x453f23e2u})
        assert(Config::Detail::IsNetworkMode(GameModeTypes(mode)));
    for (auto mode : {0u, 0xe9685ee7u, 0x0c67cee3u, 0x10ff95a6u, 0xffffffffu})
        assert(!Config::Detail::IsNetworkMode(GameModeTypes(mode)));
}
