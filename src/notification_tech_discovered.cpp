#include "c6/notification_tech_discovered.hpp"

namespace c6::reporting {

// Linux XP2 RVA 0x2d32090
bool TechDiscovered::IsDuplicate(const Notification& candidate, const Notification& other) {
    return candidate.type == other.type && candidate.Integer(0x772a31a3) == other.Integer(0x772a31a3);
}

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::TechDiscovered
// XP2 pending 0x2d321e0
GameCore::Reporting::Notification::TechDiscovered::~TechDiscovered() {
    throw "TODO: reconstruct 0x2d321e0";
}
// XP2 pending 0x2d32070
GameCore::Reporting::Notification::TechDiscovered::TechDiscovered() {
    throw "TODO: reconstruct 0x2d32070";
}
// XP2 pending 0x2d32120
void GameCore::Reporting::Notification::TechDiscovered::Register() {
    throw "TODO: reconstruct 0x2d32120";
}
// XP2 pending 0x2d32150
void GameCore::Reporting::Notification::TechDiscovered::Unregister() {
    throw "TODO: reconstruct 0x2d32150";
}
// XP2 pending 0x2d32100
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::TechDiscovered::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d32100";
}
#endif // XP2 scaffold
