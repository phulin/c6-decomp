#include "GameCore/Player/DiplomacyBlackboard.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2adcf60
int64 DiplomacyBlackboard::GetId(uint32 id, uint32 tag) const {
    return static_cast<int64>((static_cast<uint64>(id) << 32) | tag);
}

} // namespace GameCore::Player
