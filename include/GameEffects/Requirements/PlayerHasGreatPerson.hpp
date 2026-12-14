#pragma once

#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace c6::initialization { struct StartingUnit; }

namespace c6::requirements {

struct Scenario;

class PlayerHasGreatPerson : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x25c5a20
    PlayerHasGreatPerson() = default;
    // Linux XP2 RVA 0x23bd7a0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_GREAT_PERSON"; }
    explicit PlayerHasGreatPerson(Scenario& data) : data_(&data) {}
    static void GetTypeInfo(GameEffects::TypeInfo&);
    ~PlayerHasGreatPerson() override;
    bool OnInitialize(const c6::requirements::Parameters&) override;
    c6::requirements::State Test() override;
private:
    c6::requirements::Scenario* data_ = nullptr;
    Unsubscribe m_OnGreatPersonCreated{};
    Unsubscribe m_OnGreatPersonActivated{};
    Unsubscribe m_OnUnitRetreated{};
    Unsubscribe m_OnUnitDestroyed{};
    std::int32_t m_eGreatPerson{};
    void OnUnitChanged(const initialization::StartingUnit* unit);
};

} // namespace c6::requirements
