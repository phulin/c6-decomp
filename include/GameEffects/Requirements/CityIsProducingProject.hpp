#pragma once

#include "GameEffects/Objects/Societies.hpp"

namespace GameEffects::Requirements {

class CityIsProducingProject final : public SimpleRequirement {
public:
    explicit CityIsProducingProject(Simulation::Modifiers::Events::SocietyBindings& data);
    ~CityIsProducingProject() override;
    // Linux XP2 RVA 0x23774d0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_CITY_IS_PRODUCING_PROJECT"; }
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnTurnBegins(int player);
private:
    Simulation::Requirements::Unsubscribe m_OnTurnBeginsHandle{};
    Simulation::Modifiers::Events::SocietyBindings& data_;
};

} // namespace GameEffects::Requirements
