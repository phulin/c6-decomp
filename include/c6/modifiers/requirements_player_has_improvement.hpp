#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

#include <span>

namespace c6::builder { struct World; }
namespace c6::modifiers {
struct ModifierObject;
class RequirementSystem;
namespace events { struct ImprovementReference; }
}

namespace c6::requirements {

struct ImprovementConditions {
    builder::World& build;
    std::span<const std::string> types;
    std::function<std::shared_ptr<modifiers::ModifierObject>(const Object&)> resolve;

    void Register(modifiers::RequirementSystem&, std::uint32_t type);
};

class PlayerHasImprovement : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2525d20
    PlayerHasImprovement() = default;
    // Linux XP2 RVA 0x2383180
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_IMPROVEMENT"; }
    ~PlayerHasImprovement() override;
    void Bind(ImprovementConditions& data) { data_ = &data; }
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnImprovementConstructedOrDestroyed(const modifiers::events::ImprovementReference&);
private:
    void Disconnect();
    ImprovementConditions* data_ = nullptr;
    std::int32_t m_eImprovementType{};
    Unsubscribe m_ImprovementConstructedEventHandle{};
    Unsubscribe m_ImprovementDestroyedEventHandle{};
    Unsubscribe m_ImprovementPillagedEventHandle{};
    Unsubscribe m_ImprovementRepairedEventHandle{};

public:
    // XP2 declaration 0x2383190
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23834f0
    void Destruct();
};

} // namespace c6::requirements
