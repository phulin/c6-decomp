#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class EraIs : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x250cb80
    EraIs() = default;
    // Linux XP2 RVA 0x23796f0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_ERA_IS"; }
private:
    Unsubscribe m_OnGameEraChangedEventHandle{};
    Unsubscribe m_OnPlayerChangedEraHandle{};
    std::int32_t m_EraType{};
    std::int32_t m_EraChronologyIndex{};

public:
    // XP2 declaration 0x2379700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2379710
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2379850
    // XP2 declaration 0x23798c0
    void Destruct();
    // XP2 declaration 0x23798e0
    GameEffects::RequirementState Test();
    // XP2 declaration 0x2379930
    void OnPlayerChangeEra(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eOldEra, GameCore::EraTypes eEra);
    // XP2 declaration 0x2379980
    void OnGameEraChanged(GameCore::EraTypes eOldEra, GameCore::EraTypes eEra);
};

} // namespace c6::requirements
