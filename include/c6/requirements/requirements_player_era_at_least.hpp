#pragma once

#include "c6/requirements/game.hpp"

namespace c6::requirements {

class PlayerEraAtLeast : public GameRequirement {
public:
    // Linux XP2 RVA 0x251add0
    explicit PlayerEraAtLeast(GameConditions& data) : GameRequirement(data) {}
    // Linux XP2 RVA 0x237df90
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_ERA_AT_LEAST"; }
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerChangeEra(Int, Int, Int);
private:
    Int m_EraChronologyIndex{};
};

} // namespace c6::requirements
