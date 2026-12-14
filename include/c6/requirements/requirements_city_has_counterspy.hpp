#pragma once

#include "c6/modifiers/events/societies.hpp"

namespace c6::requirements {

class CityHasCounterspy final : public SimpleRequirement {
public:
    explicit CityHasCounterspy(c6::modifiers::events::SocietyBindings& data);
    ~CityHasCounterspy() override;
    // Linux XP2 RVA 0x2375810
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_CITY_HAS_COUNTERSPY"; }
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitDestroyed(const initialization::StartingUnit*);
    void OnUnitMoved(const initialization::StartingUnit*, const PlotCoord&, const PlotCoord&);
private:
    void Disconnect();
    const found_city::Record* SpyCity(const initialization::StartingUnit*) const;
    Unsubscribe m_OnUnitDestroyedHandle{}, m_OnUnitMovedHandle{};
    c6::modifiers::events::SocietyBindings& data_;
};

} // namespace c6::requirements
