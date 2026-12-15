#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace Simulation::Requirements {

struct GameConditions;

}

namespace GameEffects::Requirements {

class GameEraAtLeast : public SimpleRequirement {
public:
    explicit GameEraAtLeast(Simulation::Requirements::GameConditions& data);
    ~GameEraAtLeast() override;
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
