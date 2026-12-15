#include "GameCore/Player/GovernorID.hpp"

#include <stdexcept>

void governor_ids() {
    using GameCore::Player::GovernorID;
    const GovernorID empty, assigned(GameCore::PlayerTypes(0x10007), 0x80000001u);
    if (!empty.IsInvalid() || empty.GetBits() != 0xffffffff004dffffULL ||
        assigned.GetBits() != 0x80000001004d0007ULL)
        throw std::runtime_error("governor component identity");
}
