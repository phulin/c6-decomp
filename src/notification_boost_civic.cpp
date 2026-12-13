#include "c6/notification_boost_civic.hpp"

namespace c6::reporting {

// Linux XP2 RVA 0x2d29090
bool BoostCivic::IsDuplicate(const Notification& candidate, const Notification& other) {
    return candidate.type == other.type && candidate.Integer(0xe4d94f18) == other.Integer(0xe4d94f18);
}

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::BoostCivic
// XP2 pending 0x2d291e0
GameCore::Reporting::Notification::BoostCivic::~BoostCivic() {
    throw "TODO: reconstruct 0x2d291e0";
}
// XP2 pending 0x2d29070
GameCore::Reporting::Notification::BoostCivic::BoostCivic() {
    throw "TODO: reconstruct 0x2d29070";
}
// XP2 pending 0x2d29120
void GameCore::Reporting::Notification::BoostCivic::Register() {
    throw "TODO: reconstruct 0x2d29120";
}
// XP2 pending 0x2d29150
void GameCore::Reporting::Notification::BoostCivic::Unregister() {
    throw "TODO: reconstruct 0x2d29150";
}
// XP2 pending 0x2d29100
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::BoostCivic::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d29100";
}
#endif // XP2 scaffold
