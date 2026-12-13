#include "c6/notification_dedication_quest.hpp"

namespace c6::reporting {

// Linux XP2 RVA 0x2d2b950
bool DedicationQuest::IsDuplicate(const Notification& candidate, const Notification& other) {
    if (candidate.type != other.type) return false;
    const auto first = candidate.Integer(0xf06a2af2);
    const auto second = candidate.Integer(0x876d1a64);
    const auto a = other.Integer(0xf06a2af2);
    const auto b = other.Integer(0x876d1a64);
    return first == a && second == b;
}

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::DedicationQuest
// XP2 pending 0x2d2baf0
GameCore::Reporting::Notification::DedicationQuest::~DedicationQuest() {
    throw "TODO: reconstruct 0x2d2baf0";
}
// XP2 pending 0x2d2b930
GameCore::Reporting::Notification::DedicationQuest::DedicationQuest() {
    throw "TODO: reconstruct 0x2d2b930";
}
// XP2 pending 0x2d2ba30
void GameCore::Reporting::Notification::DedicationQuest::Register() {
    throw "TODO: reconstruct 0x2d2ba30";
}
// XP2 pending 0x2d2ba60
void GameCore::Reporting::Notification::DedicationQuest::Unregister() {
    throw "TODO: reconstruct 0x2d2ba60";
}
// XP2 pending 0x2d2ba10
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::DedicationQuest::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2ba10";
}
#endif // XP2 scaffold
