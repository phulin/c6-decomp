#pragma once

#include "Data/TypedVariant.hpp"
#include "GameCore/Player/UnitID.hpp"

namespace GameCore::Reporting::Event {

class UnitMoved {
public:
    using ParameterMap = Data::TypedVariantMap;
    UnitMoved(const Player::UnitID& unit, const Simulation::PlotCoord& location, bool from_visible, bool to_visible,
              std::uint32_t state_change, GameCore::Player::ComponentID parent);
    [[nodiscard]] const ParameterMap& Get() const;
    // XP2 declaration 0x2c439e0
    ~UnitMoved();
private:
    ParameterMap m_kParameters;
};

} // namespace GameCore::Reporting::Event
