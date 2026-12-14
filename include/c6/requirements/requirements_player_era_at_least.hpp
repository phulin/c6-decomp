#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x237dfa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237e0f0
    // XP2 declaration 0x237e150
    void Destruct();
};

} // namespace c6::requirements
