#include "c6/notification_reciprocal_player.hpp"

namespace c6::reporting {

// Linux XP2 RVA 0x2d31e60
bool ReciprocalPlayer::IsDuplicate(const Notification& candidate, const Notification& other) {
    if (candidate.type != other.type) return false;
    const auto first = candidate.Integer(0xf06a2af2);
    const auto second = candidate.Integer(0x876d1a64);
    const auto a = other.Integer(0xf06a2af2);
    const auto b = other.Integer(0x876d1a64);
    return (first == a && second == b) || (first == b && second == a);
}

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ReciprocalPlayer
// XP2 pending 0x2d32050
GameCore::Reporting::Notification::ReciprocalPlayer::~ReciprocalPlayer() {
    throw "TODO: reconstruct 0x2d32050";
}
// XP2 pending 0x2d31e40
GameCore::Reporting::Notification::ReciprocalPlayer::ReciprocalPlayer() {
    throw "TODO: reconstruct 0x2d31e40";
}
// XP2 pending 0x2d31f50
void GameCore::Reporting::Notification::ReciprocalPlayer::Register() {
    throw "TODO: reconstruct 0x2d31f50";
}
// XP2 pending 0x2d31fc0
void GameCore::Reporting::Notification::ReciprocalPlayer::Unregister() {
    throw "TODO: reconstruct 0x2d31fc0";
}
// XP2 pending 0x2d31f30
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::ReciprocalPlayer::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d31f30";
}
#endif // XP2 scaffold
