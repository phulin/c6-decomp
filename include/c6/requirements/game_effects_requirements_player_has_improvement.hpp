#pragma once

#include "c6/requirements.hpp"

namespace c6::requirements {

class PlayerHasImprovement : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2525d20
    PlayerHasImprovement() = default;
    // Linux XP2 RVA 0x2383180
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_IMPROVEMENT"; }
private:
    std::int32_t m_eImprovementType{};
    Unsubscribe m_ImprovementConstructedEventHandle{};
    Unsubscribe m_ImprovementDestroyedEventHandle{};
    Unsubscribe m_ImprovementPillagedEventHandle{};
    Unsubscribe m_ImprovementRepairedEventHandle{};
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasImprovement
namespace GameEffects::Requirements {
class PlayerHasImprovement : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2383420
    // XP2 declaration 0x23834f0
    virtual ~PlayerHasImprovement();  // virtual slot 0
    // XP2 declaration 0x2383190
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23831a0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x2383510
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x2383560
    void OnImprovementConstructedOrDestroyed(const GameEffects::ImprovementReference & improvement);
    GameCore::ImprovementTypes m_eImprovementType;  // offset 0x88
    GameCore::Message::Handle m_ImprovementConstructedEventHandle;  // offset 0x90
    GameCore::Message::Handle m_ImprovementDestroyedEventHandle;  // offset 0xa0
    GameCore::Message::Handle m_ImprovementPillagedEventHandle;  // offset 0xb0
    GameCore::Message::Handle m_ImprovementRepairedEventHandle;  // offset 0xc0
};
}
#endif // XP2 scaffold
