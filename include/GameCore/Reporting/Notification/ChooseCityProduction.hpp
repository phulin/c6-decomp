#pragma once

#include "Simulation/NotificationFactory.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class ChooseCityProduction : public GameCore::Reporting::Notification::Instance {
protected:
    // XP2 declaration 0x2d29880
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static Simulation::Reporting::NotificationFactory Create;
public:
    // XP2 declaration 0x2d298a0
    static void Register(Manager&);
    // XP2 declaration 0x2d29960
    virtual ~ChooseCityProduction();
};

} // namespace GameCore::Reporting::Notification
