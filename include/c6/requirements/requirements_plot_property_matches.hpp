#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class PlotPropertyMatches : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2549300
    PlotPropertyMatches() = default;
    // Linux XP2 RVA 0x238eca0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLOT_PROPERTY_MATCHES"; }
private:
    bool m_bFixedPlot{};
    Unsubscribe m_UnitMovedEventHandle{};
    Unsubscribe m_PlotPropertyChangedEventHandle{};
    std::uint32_t m_propertyKey{};
    std::int32_t m_propertyMinimum{};

public:
    // XP2 declaration 0x238ecb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x238ecc0
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x238ef40
    // XP2 declaration 0x238efc0
    void Destruct();
    // XP2 declaration 0x238efe0
    GameEffects::RequirementState Test();
    // XP2 declaration 0x238f050
    void OnPlotPropertyChanged(GameCore::PlotCoord location, unsigned int uiKey, int eChangeType);
};

} // namespace c6::requirements
