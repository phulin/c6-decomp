#include "c6/notification_boost_tech.hpp"

namespace c6::reporting {

// Linux XP2 RVA 0x2d29230
bool BoostTech::IsDuplicate(const Notification& candidate, const Notification& other) {
    return candidate.type == other.type && candidate.Integer(0x772a31a3) == other.Integer(0x772a31a3);
}

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::BoostTech
// XP2 pending 0x2d29380
GameCore::Reporting::Notification::BoostTech::~BoostTech() {
    throw "TODO: reconstruct 0x2d29380";
}
// XP2 pending 0x2d29210
GameCore::Reporting::Notification::BoostTech::BoostTech() {
    throw "TODO: reconstruct 0x2d29210";
}
// XP2 pending 0x2d292c0
void GameCore::Reporting::Notification::BoostTech::Register() {
    throw "TODO: reconstruct 0x2d292c0";
}
// XP2 pending 0x2d292f0
void GameCore::Reporting::Notification::BoostTech::Unregister() {
    throw "TODO: reconstruct 0x2d292f0";
}
// XP2 pending 0x2d292a0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::BoostTech::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d292a0";
}
#endif // XP2 scaffold
