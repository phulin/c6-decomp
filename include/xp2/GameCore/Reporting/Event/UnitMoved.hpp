#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Reporting::Event {

class UnitMoved {
public:
    // XP2 declaration 0x2c439e0
    ~UnitMoved();
private:
    GameCore::Reporting::Event::ParameterMap m_kParameters;  // 0x0
};

} // namespace xp2::GameCore::Reporting::Event
