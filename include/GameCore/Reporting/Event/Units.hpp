#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Reporting/Notification/Manager.hpp"

namespace c6::reporting {

class UnitMoved {
public:
    using ParameterMap = std::map<std::uint32_t, std::variant<NotificationTarget, PlotCoord, bool, std::uint32_t>>;
    UnitMoved(NotificationTarget unit, PlotCoord location, bool from_visible, bool to_visible,
              std::uint32_t state_change, NotificationTarget parent);
    [[nodiscard]] const ParameterMap& Get() const;
private:
    ParameterMap parameters;

public:
    // XP2 declaration 0x2c439e0
    void Destruct();
};

} // namespace c6::reporting
