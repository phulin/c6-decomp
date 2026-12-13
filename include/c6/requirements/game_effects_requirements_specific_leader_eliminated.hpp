#pragma once

#include "c6/requirements.hpp"

namespace c6::requirements {

class SpecificLeaderEliminated : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x254fef0
    SpecificLeaderEliminated() = default;
    // Linux XP2 RVA 0x23917b0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_SPECIFIC_LEADER_ELIMINATED"; }
private:
    Unsubscribe m_OnPlayerTurnStartHandle{};
    std::int32_t m_eSpecificLeader{};
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::SpecificLeaderEliminated
namespace GameEffects::Requirements {
class SpecificLeaderEliminated : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23918e0
    // XP2 declaration 0x2391940
    virtual ~SpecificLeaderEliminated();  // virtual slot 0
    // XP2 declaration 0x23917c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23917d0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x2391960
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x2391a50
    void OnPlayerTurnStart(const GameEffects::PlayerReference & player);
    GameCore::Message::Handle m_OnPlayerTurnStartHandle;  // offset 0x88
    GameCore::LeaderTypes m_eSpecificLeader;  // offset 0x98
};
}
#endif // XP2 scaffold
