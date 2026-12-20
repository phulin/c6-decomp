#pragma once

#include "Simulation/NotificationFactory.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class PrideMomentRecorded : public GameCore::Reporting::Notification::Instance {
public:
    static bool IsDuplicate(const Instance& candidate, const Instance& other);
    // XP2 declaration 0x2d31620
    PrideMomentRecorded();
    // XP2 declaration 0x2d316b0
    static void Register(Manager&);
protected:
    // XP2 declaration 0x2d316e0
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static Simulation::Reporting::NotificationFactory Create;
public:
    // XP2 declaration 0x2d31790
    virtual ~PrideMomentRecorded();
};

} // namespace GameCore::Reporting::Notification
