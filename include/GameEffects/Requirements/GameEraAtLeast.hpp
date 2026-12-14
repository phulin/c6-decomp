#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace Simulation::Requirements {

struct GameConditions;

}

namespace GameEffects::Requirements {

class GameEraAtLeast : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x250ebd0
    explicit GameEraAtLeast(Simulation::Requirements::GameConditions& data) : data_(&data) {}
    // Linux XP2 RVA 0x237a240
    // Linux XP2 RVA 0x237a2a0
    ~GameEraAtLeast() override { if (m_OnPlayerChangeEraEventHandle) m_OnPlayerChangeEraEventHandle(); }
    // Linux XP2 RVA 0x2379ff0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_GAME_ERA_ATLEAST"; }
    bool OnInitialize(const Simulation::Requirements::Parameters& p) override;
    bool IsEraReached() const;
    GameEffects::RequirementState Test() override;
    void OnPlayerChangeEra(std::int32_t, std::int32_t, std::int32_t next);
private:
    Simulation::Requirements::GameConditions* data_;
    Simulation::Requirements::Unsubscribe m_OnPlayerChangeEraEventHandle{};
    std::int32_t m_eraDefIndex{};
    std::int32_t m_minGameEraChronIndex{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237a010
    void PushTextArguments(GameEffects::LocalizedString & str) const;
};

} // namespace GameEffects::Requirements
