#pragma once

#include "c6/game_requirements.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerEraAtLeast
namespace GameEffects::Requirements {
class PlayerEraAtLeast : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237e0f0
    // XP2 declaration 0x237e150
    virtual ~PlayerEraAtLeast();  // virtual slot 0
    // XP2 declaration 0x237dfa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    GameCore::Message::Handle m_OnPlayerChangedEraHandle;  // offset 0x88
    GameCore::EraTypes m_EraType;  // offset 0x98
    int m_EraChronologyIndex;  // offset 0x9c
};
}
#endif // XP2 scaffold
