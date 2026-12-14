#pragma once

#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameCore/Map/IInstance.hpp"

namespace c6::requirements {

struct Scenario;

class PlotPropertyMatches : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2549300
    PlotPropertyMatches() = default;
    // Linux XP2 RVA 0x238eca0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLOT_PROPERTY_MATCHES"; }
    explicit PlotPropertyMatches(Scenario& data) : data_(&data) {}
    static void GetTypeInfo(GameEffects::TypeInfo&);
    ~PlotPropertyMatches() override;
    bool OnInitialize(const c6::requirements::Parameters&) override;
    c6::requirements::State Test() override;
private:
    c6::requirements::Scenario* data_ = nullptr;
    bool m_bFixedPlot{};
    Unsubscribe m_UnitMovedEventHandle{};
    Unsubscribe m_PlotPropertyChangedEventHandle{};
    std::uint32_t m_propertyKey{};
    std::int32_t m_propertyMinimum{};
    void OnPlotPropertyChanged(PlotCoord location, unsigned, int);
};

} // namespace c6::requirements
