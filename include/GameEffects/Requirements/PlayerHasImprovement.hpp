#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/SimpleRequirement.hpp"

#include <span>

namespace GameCore::Map::Improvement { struct Builder; }
namespace GameEffects::Objects { struct ModifierObject; }

namespace GameEffects {

class RequirementSystem;

struct ImprovementReference;

} // namespace GameEffects

namespace Simulation::Requirements {

struct ImprovementConditions {
    GameCore::Map::Improvement::Builder& build;
    std::span<const std::string> types;
    std::function<std::shared_ptr<GameEffects::Objects::ModifierObject>(const Object&)> resolve;

    void Register(GameEffects::RequirementSystem&, std::uint32_t type);
};

}

namespace GameEffects::Requirements {

class PlayerHasImprovement : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2525d20
    PlayerHasImprovement() = default;
    // Linux XP2 RVA 0x2383180
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_IMPROVEMENT"; }
    ~PlayerHasImprovement() override;
    void Bind(Simulation::Requirements::ImprovementConditions& data) { data_ = &data; }
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnImprovementConstructedOrDestroyed(const GameEffects::ImprovementReference&);
private:
    void Disconnect();
    Simulation::Requirements::ImprovementConditions* data_ = nullptr;
    std::int32_t m_eImprovementType{};
    Simulation::Requirements::Unsubscribe m_ImprovementConstructedEventHandle{};
    Simulation::Requirements::Unsubscribe m_ImprovementDestroyedEventHandle{};
    Simulation::Requirements::Unsubscribe m_ImprovementPillagedEventHandle{};
    Simulation::Requirements::Unsubscribe m_ImprovementRepairedEventHandle{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
