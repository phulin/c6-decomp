#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/ScenarioVictory.hpp"

namespace c6::requirements {

class EraIs : public ScenarioRequirement {
public:
    // Linux XP2 RVA 0x250cb80
    explicit EraIs(ScenarioBindings& data) : ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x23796f0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_ERA_IS"; }
    ~EraIs() override;
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnGameEraChanged(int old_era, int new_era);
    void OnPlayerChangeEra(int player, int old_era, int new_era);
private:
    std::array<Unsubscribe, 1> handles_{};
    std::int32_t m_EraChronologyIndex{};
};

} // namespace c6::requirements
