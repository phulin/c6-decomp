#include "c6/reporting_event_units.hpp"

#include <stdexcept>

int main() {
    using namespace c6;
    const NotificationTarget unit{3, 1, 0xfedc1234}, parent{2, 3, 65539};
    const PlotCoord place{12, -3};
    const reporting::UnitMoved move{unit, place, true, false, 0xabcdef01, parent};
    const auto& values = move.Get();
    if (&values != &move.Get() || values.size() != 6 ||
        std::get<NotificationTarget>(values.at(0xf0548bb7)) != unit ||
        std::get<PlotCoord>(values.at(0x8c468e3c)) != place ||
        !std::get<bool>(values.at(0x476bda03)) || std::get<bool>(values.at(0xc6a27b74)) ||
        std::get<std::uint32_t>(values.at(0x15808e44)) != 0xabcdef01 ||
        std::get<NotificationTarget>(values.at(0xc02eac8a)) != parent)
        throw std::runtime_error("typed movement payload and stable parameter reference");
    for (auto absent : {NotificationTarget{-1, 1, 7}, NotificationTarget{0, 1, UINT32_MAX}}) {
        const reporting::UnitMoved other{unit, place, false, true, 0, absent};
        if (other.Get().size() != 5 || other.Get().contains(0xc02eac8a))
            throw std::runtime_error("invalid parent omitted");
    }
}

#if 0 // XP2 scaffold
// GameCore::Reporting::Event::UnitMoved
// XP2 test 0x2c439e0
void test_0x2c439e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c439e0";
}
#endif // XP2 scaffold
