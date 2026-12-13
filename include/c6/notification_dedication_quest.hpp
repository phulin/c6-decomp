#pragma once

#include "c6/blocking.hpp"

namespace c6::reporting {

struct DedicationQuest {
    static bool IsDuplicate(const Notification& candidate, const Notification& other);
};

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::DedicationQuest
namespace GameCore::Reporting::Notification {
class DedicationQuest : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2baf0
    virtual ~DedicationQuest();  // virtual slot 0
    // XP2 declaration 0x2d2b930
    DedicationQuest();
    // XP2 declaration 0x2d2ba30
    static void Register();
    // XP2 declaration 0x2d2ba60
    static void Unregister();
protected:
    // XP2 declaration 0x2d2ba10
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold
