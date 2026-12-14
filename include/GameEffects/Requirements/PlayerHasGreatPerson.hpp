#pragma once

#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameCore::Unit { struct Instance; }

namespace Simulation::Requirements {

struct Scenario;

}

namespace GameEffects::Requirements {

class PlayerHasGreatPerson : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x25c5a20
    PlayerHasGreatPerson() = default;
    // Linux XP2 RVA 0x23bd7a0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_GREAT_PERSON"; }
    explicit PlayerHasGreatPerson(Simulation::Requirements::Scenario& data) : data_(&data) {}
    static void GetTypeInfo(GameEffects::TypeInfo&);
    ~PlayerHasGreatPerson() override;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
private:
    Simulation::Requirements::Scenario* data_ = nullptr;
    Simulation::Requirements::Unsubscribe m_OnGreatPersonCreated{};
    Simulation::Requirements::Unsubscribe m_OnGreatPersonActivated{};
    Simulation::Requirements::Unsubscribe m_OnUnitRetreated{};
    Simulation::Requirements::Unsubscribe m_OnUnitDestroyed{};
    std::int32_t m_eGreatPerson{};
    void OnUnitChanged(const GameCore::Unit::Instance* unit);
};

} // namespace GameEffects::Requirements
