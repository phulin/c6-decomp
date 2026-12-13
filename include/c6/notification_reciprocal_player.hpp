#pragma once

#include "c6/blocking.hpp"

namespace c6::reporting {

struct ReciprocalPlayer {
    static bool IsDuplicate(const Notification& candidate, const Notification& other);
};

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ReciprocalPlayer
namespace GameCore::Reporting::Notification {
class ReciprocalPlayer : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d32050
    virtual ~ReciprocalPlayer();  // virtual slot 0
    // XP2 declaration 0x2d31e40
    ReciprocalPlayer();
    // XP2 declaration 0x2d31f50
    static void Register();
    // XP2 declaration 0x2d31fc0
    static void Unregister();
protected:
    // XP2 declaration 0x2d31f30
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold
