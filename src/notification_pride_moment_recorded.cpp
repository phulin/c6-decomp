#include "c6/notification_pride_moment_recorded.hpp"

namespace c6::reporting {

// Linux XP2 RVA 0x2d31640
bool PrideMomentRecorded::IsDuplicate(const Notification& candidate, const Notification& other) {
    return candidate.BaseDuplicate(other) && candidate.Integer(0x68081e66) == other.Integer(0x68081e66);
}

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::PrideMomentRecorded
// XP2 pending 0x2d31790
GameCore::Reporting::Notification::PrideMomentRecorded::~PrideMomentRecorded() {
    throw "TODO: reconstruct 0x2d31790";
}
// XP2 pending 0x2d31620
GameCore::Reporting::Notification::PrideMomentRecorded::PrideMomentRecorded() {
    throw "TODO: reconstruct 0x2d31620";
}
// XP2 pending 0x2d316b0
void GameCore::Reporting::Notification::PrideMomentRecorded::Register() {
    throw "TODO: reconstruct 0x2d316b0";
}
// XP2 pending 0x2d31700
void GameCore::Reporting::Notification::PrideMomentRecorded::Unregister() {
    throw "TODO: reconstruct 0x2d31700";
}
// XP2 pending 0x2d316e0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::PrideMomentRecorded::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d316e0";
}
#endif // XP2 scaffold
