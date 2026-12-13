#pragma once

#include "c6/requirements.hpp"

namespace c6::requirements {

class PlayerEraAtLeast : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x251add0
    PlayerEraAtLeast() = default;
    // Linux XP2 RVA 0x237df90
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_ERA_AT_LEAST"; }
private:
    Unsubscribe m_OnPlayerChangedEraHandle{};
    std::int32_t m_EraType{};
    std::int32_t m_EraChronologyIndex{};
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
    // XP2 declaration 0x237dfb0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x237e170
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x237e1e0
    void OnPlayerChangeEra(GameCore::PlayerTypes playerID, GameCore::EraTypes eOldEra, GameCore::EraTypes eEra);
    GameCore::Message::Handle m_OnPlayerChangedEraHandle;  // offset 0x88
    GameCore::EraTypes m_EraType;  // offset 0x98
    int m_EraChronologyIndex;  // offset 0x9c
};
}
#endif // XP2 scaffold
