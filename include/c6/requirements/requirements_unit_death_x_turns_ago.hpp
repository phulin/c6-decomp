#pragma once

#include "c6/modifiers/events/plot_events.hpp"

namespace c6::requirements {

class UnitDeathXTurnsAgo : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2557c50
    UnitDeathXTurnsAgo() = default;
    explicit UnitDeathXTurnsAgo(c6::modifiers::events::PlotEvents&);
    ~UnitDeathXTurnsAgo() override;
    // Linux XP2 RVA 0x2396520
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_UNITDEATH_X_TURNS_AGO"; }
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const c6::requirements::Parameters&) override;
    c6::requirements::State Test() override;
private:
    c6::modifiers::events::PlotEvents* data_ = nullptr;
    Unsubscribe m_OnTurnProgressed{};
    std::int32_t m_TurnDifference{};
    bool m_bScale{};
    std::uint32_t m_eScalingType{};
};

} // namespace c6::requirements
