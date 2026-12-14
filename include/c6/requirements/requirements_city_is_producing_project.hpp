#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class CityIsProducingProject : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2504180
    CityIsProducingProject() = default;
    // Linux XP2 RVA 0x23774d0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_CITY_IS_PRODUCING_PROJECT"; }
private:
    Unsubscribe m_OnTurnBeginsHandle{};

public:
    // XP2 declaration 0x23774e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23774f0
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23775c0
    // XP2 declaration 0x2377620
    void Destruct();
    // XP2 declaration 0x2377640
    GameEffects::RequirementState Test();
    // XP2 declaration 0x23776b0
    void OnTurnBegins(const GameCore::PlayerTypes ePlayer);
};

} // namespace c6::requirements
