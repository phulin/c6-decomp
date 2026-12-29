#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"

#include <cassert>

int main() {
    using namespace GameCore;
    using namespace Reporting::Notification;
    using Severity = Notifications::Severity::Types;
    const uint hashes[] = {0xfbd0c5d4, 0x28f649bb, 0x386ff61e, 0xba9f3062, 0x6e897878};
    for (uint i = 0; i < 5; ++i) {
        assert(GetSeverityTypeFromHash(hashes[i]) == Severity(i));
        assert(GetSeverityTypeFromHash(i) == Severity(i));
    }
    assert(GetSeverityTypeFromHash(5) == Severity::NO_SEVERITY);
    assert(GetSeverityTypeFromHash(0xffffffff) == Severity::NO_SEVERITY);
    assert(Reporting::Event::Enable(false));
    assert(!Reporting::Event::IsEnabled());
    assert(Reporting::ConfigurationEvent::Enable(false));
    assert(Reporting::Status::IsEnabled());
    assert(Reporting::Status::Enable(false));
    assert(!Reporting::Event::Enable(true));
    assert(!Reporting::ConfigurationEvent::IsEnabled());
    assert(!Reporting::ConfigurationEvent::Enable(true));
    assert(!Reporting::Status::Enable(true));
    PlayerNotifications notifications{};
    assert(notifications.GetList().empty());
    assert(!notifications.Find(0));
    const PlayerNotifications& view = notifications;
    assert(!view.Find(1));

    PoolType pool;
    pool.push_back(nullptr);
    pool.Clear();
    assert(pool.empty());
    pool.Clear();
}
