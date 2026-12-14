#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Game.hpp"

namespace c6::requirements {

// Linux XP2 RVA 0x237e0f0
// Linux XP2 RVA 0x237e150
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
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace c6::requirements
