#pragma once

#include "GameEffects/Objects/Societies.hpp"

namespace GameEffects::Requirements {

class CityHasCounterspy final : public SimpleRequirement {
public:
    explicit CityHasCounterspy(Simulation::Modifiers::Events::SocietyBindings& data);
    ~CityHasCounterspy() override;
    // Linux XP2 RVA 0x2375810
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_CITY_HAS_COUNTERSPY"; }
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnUnitDestroyed(const GameCore::Unit::Instance*);
    void OnUnitMoved(const GameCore::Unit::Instance*, const Simulation::PlotCoord&, const Simulation::PlotCoord&);
private:
    void Disconnect();
    const GameCore::City::Instance* SpyCity(const GameCore::Unit::Instance*) const;
    Simulation::Requirements::Unsubscribe m_OnUnitDestroyedHandle{}, m_OnUnitMovedHandle{};
    Simulation::Modifiers::Events::SocietyBindings& data_;
};

} // namespace GameEffects::Requirements
