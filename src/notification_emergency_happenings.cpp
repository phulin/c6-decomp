#include "c6/notification_emergency_happenings.hpp"

namespace c6::reporting {

// Linux XP2 RVA 0x2d2c6f0
bool EmergencyHappenings::IsDuplicate(const Notification& candidate, const Notification& other) {
    if (candidate.type != other.type) return false;
    const auto first = candidate.Integer(0xf06a2af2);
    const auto second = candidate.Integer(0x876d1a64);
    const auto a = other.Integer(0xf06a2af2);
    const auto b = other.Integer(0x876d1a64);
    return first == a && second == b;
}

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::EmergencyHappenings
// XP2 pending 0x2d2c8d0
GameCore::Reporting::Notification::EmergencyHappenings::~EmergencyHappenings() {
    throw "TODO: reconstruct 0x2d2c8d0";
}
// XP2 pending 0x2d2c6d0
GameCore::Reporting::Notification::EmergencyHappenings::EmergencyHappenings() {
    throw "TODO: reconstruct 0x2d2c6d0";
}
// XP2 pending 0x2d2c7d0
void GameCore::Reporting::Notification::EmergencyHappenings::Register() {
    throw "TODO: reconstruct 0x2d2c7d0";
}
// XP2 pending 0x2d2c840
void GameCore::Reporting::Notification::EmergencyHappenings::Unregister() {
    throw "TODO: reconstruct 0x2d2c840";
}
// XP2 pending 0x2d2c7b0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::EmergencyHappenings::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2c7b0";
}
#endif // XP2 scaffold
