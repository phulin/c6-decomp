#include "Reconstruction/inc/GameCore/Diplomacy/Session/Functions.hpp"

namespace GameCore::Diplomacy::Session {

// Linux XP2 RVA 0x2917b40
SessionID MakeID(PlayerTypes ePlayer1, PlayerTypes ePlayer2) {
    const auto first = static_cast<SessionID>(ePlayer1);
    const auto second = static_cast<SessionID>(ePlayer2);
    return ePlayer1 < ePlayer2 ? (first << 16) | (second & 0xffffu)
                               : (second << 16) | (first & 0xffffu);
}

// Linux XP2 RVA 0x2917b60
PlayerTypes GetPlayer1FromID(SessionID id) { return static_cast<PlayerTypes>(id & 0xffffu); }

// Linux XP2 RVA 0x2917b70
PlayerTypes GetPlayer2FromID(SessionID id) { return static_cast<PlayerTypes>(id >> 16); }

} // namespace GameCore::Diplomacy::Session
