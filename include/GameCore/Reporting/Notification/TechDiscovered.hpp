#pragma once

#include "Simulation/NotificationFactory.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class TechDiscovered : public GameCore::Reporting::Notification::Instance {
public:
    static bool IsDuplicate(const Instance& candidate, const Instance& other);
    // XP2 declaration 0x2d32070
    TechDiscovered();
protected:
    // XP2 declaration 0x2d32100
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static Simulation::Reporting::NotificationFactory Create;
public:
    // XP2 declaration 0x2d32120
    static void Register(Manager&);
    // XP2 declaration 0x2d321e0
    virtual ~TechDiscovered();
};

} // namespace GameCore::Reporting::Notification
