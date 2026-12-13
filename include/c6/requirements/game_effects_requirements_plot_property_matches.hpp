#pragma once

#include "c6/requirements.hpp"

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
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotPropertyMatches
namespace GameEffects::Requirements {
class PlotPropertyMatches : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x238ef40
    // XP2 declaration 0x238efc0
    virtual ~PlotPropertyMatches();  // virtual slot 0
    // XP2 declaration 0x238ecb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238ecc0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x238efe0
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x238f050
    void OnPlotPropertyChanged(GameCore::PlotCoord location, uint uiKey, int eChangeType);
    bool m_bFixedPlot;  // offset 0x88
    GameCore::Message::Handle m_UnitMovedEventHandle;  // offset 0x90
    GameCore::Message::Handle m_PlotPropertyChangedEventHandle;  // offset 0xa0
    Data::VariantKey m_propertyKey;  // offset 0xb0
    int m_propertyMinimum;  // offset 0xb4
};
}
#endif // XP2 scaffold
