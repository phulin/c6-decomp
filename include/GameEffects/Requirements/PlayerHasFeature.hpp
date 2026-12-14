#pragma once

#include "GameEffects/Requirements/City.hpp"

namespace Simulation::Requirements {

struct PlayerQueries;

}

namespace GameEffects::Requirements {

class PlayerHasFeature final : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2524050
    PlayerHasFeature() = default;
    ~PlayerHasFeature() override;
    // Linux XP2 RVA 0x2381a30
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_FEATURE"; }
    static void GetTypeInfo(GameEffects::TypeInfo&);
    void Bind(const Simulation::Requirements::PlayerQueries&, const Simulation::Requirements::CityQueries&);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnFeatureChanged(const GameCore::Map::IInstance::Plot*, std::int32_t feature);

private:
    void Disconnect();
    const GameCore::Player::Instance* Subject() const;
    const Simulation::Requirements::PlayerQueries* players_ = nullptr;
    const Simulation::Requirements::CityQueries* cities_ = nullptr;
    Simulation::Requirements::Unsubscribe m_OnFeaturePlacedHandle{};
    Simulation::Requirements::Unsubscribe m_OnFeatureRemovedHandle{};
    Simulation::Requirements::Unsubscribe m_OnPlotAnnexedHandle{};
    std::int32_t m_PlayerId = -1;
    std::int32_t m_Feature = -1;
};

} // namespace GameEffects::Requirements
