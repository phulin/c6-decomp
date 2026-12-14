#pragma once

#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameCore/Map/IInstance.hpp"

namespace Simulation::Requirements {

struct Scenario;

}

namespace GameEffects::Requirements {

class PlotPropertyMatches : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2549300
    PlotPropertyMatches() = default;
    // Linux XP2 RVA 0x238eca0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLOT_PROPERTY_MATCHES"; }
    explicit PlotPropertyMatches(Simulation::Requirements::Scenario& data) : data_(&data) {}
    static void GetTypeInfo(GameEffects::TypeInfo&);
    ~PlotPropertyMatches() override;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
private:
    Simulation::Requirements::Scenario* data_ = nullptr;
    bool m_bFixedPlot{};
    Simulation::Requirements::Unsubscribe m_UnitMovedEventHandle{};
    Simulation::Requirements::Unsubscribe m_PlotPropertyChangedEventHandle{};
    std::uint32_t m_propertyKey{};
    std::int32_t m_propertyMinimum{};
    void OnPlotPropertyChanged(Simulation::PlotCoord location, unsigned, int);
};

} // namespace GameEffects::Requirements
