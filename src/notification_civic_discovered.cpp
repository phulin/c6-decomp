#include "c6/notification_civic_discovered.hpp"

namespace c6::reporting {

// Linux XP2 RVA 0x2d2a6a0
bool CivicDiscovered::IsDuplicate(const Notification& candidate, const Notification& other) {
    return candidate.type == other.type && candidate.Integer(0xe4d94f18) == other.Integer(0xe4d94f18);
}

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::CivicDiscovered
// XP2 pending 0x2d2a7f0
GameCore::Reporting::Notification::CivicDiscovered::~CivicDiscovered() {
    throw "TODO: reconstruct 0x2d2a7f0";
}
// XP2 pending 0x2d2a680
GameCore::Reporting::Notification::CivicDiscovered::CivicDiscovered() {
    throw "TODO: reconstruct 0x2d2a680";
}
// XP2 pending 0x2d2a730
void GameCore::Reporting::Notification::CivicDiscovered::Register() {
    throw "TODO: reconstruct 0x2d2a730";
}
// XP2 pending 0x2d2a760
void GameCore::Reporting::Notification::CivicDiscovered::Unregister() {
    throw "TODO: reconstruct 0x2d2a760";
}
// XP2 pending 0x2d2a710
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::CivicDiscovered::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2a710";
}
#endif // XP2 scaffold
