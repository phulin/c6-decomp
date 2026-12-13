#pragma once

#include "c6/blocking.hpp"

namespace c6::reporting {

class UnitMoved {
public:
    using ParameterMap = std::map<std::uint32_t, std::variant<NotificationTarget, PlotCoord, bool, std::uint32_t>>;
    UnitMoved(NotificationTarget unit, PlotCoord location, bool from_visible, bool to_visible,
              std::uint32_t state_change, NotificationTarget parent);
    [[nodiscard]] const ParameterMap& Get() const;
private:
    ParameterMap parameters;
};

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Event::UnitMoved
namespace GameCore::Reporting::Event {
class UnitMoved {
public:
    // XP2 declaration 0x2c439e0
    ~UnitMoved();
private:
    GameCore::Reporting::Event::ParameterMap m_kParameters;  // offset 0x0
};
}
#endif // XP2 scaffold
