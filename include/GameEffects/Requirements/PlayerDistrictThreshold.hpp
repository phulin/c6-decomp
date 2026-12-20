#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Player.hpp"

namespace Simulation { struct DistrictWork; }

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23ba390
// Linux XP2 RVA 0x23ba460
class PlayerDistrictThreshold : public Simulation::Requirements::PlayerRequirement {
public:
    explicit PlayerDistrictThreshold(Simulation::Requirements::PlayerQueries queries);
    // Linux XP2 RVA 0x23b9b00
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_DISTRICT_THRESHOLD"; }
    bool OnInitialize(const RequirementParameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityBuilt(GameCore::City::Instance*);
    void OnCityDestroyed(const GameCore::City::Instance*);
    void OnCityPopulationChanged(const GameCore::City::Instance*, std::int32_t);
    void OnDistrictConstructed(Simulation::DistrictWork* const&);
private:
    std::int32_t m_iDistrictPercentThreshold{};
    std::int32_t m_iMinNumberDistricts{};
    bool m_bAboveThreshold{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
