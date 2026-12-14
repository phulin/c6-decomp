#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Player.hpp"

namespace Simulation::Requirements {

struct CitySignals;
struct CityView;

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23ba390
// Linux XP2 RVA 0x23ba460
class PlayerDistrictThreshold : public Simulation::Requirements::PlayerRequirement {
public:
    // Linux XP2 RVA 0x25be4d0
    PlayerDistrictThreshold(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::CitySignals& cities)
        : Simulation::Requirements::PlayerRequirement(std::move(queries)), cities_(cities) {}
    // Linux XP2 RVA 0x23b9b00
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_DISTRICT_THRESHOLD"; }
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityBuilt(const Simulation::Requirements::CityView&);
    void OnCityDestroyed(const Simulation::Requirements::CityView&);
    void OnCityPopulationChanged(const Simulation::Requirements::CityView&, std::int32_t);
    void OnDistrictConstructed(std::int32_t city_owner);
private:
    Simulation::Requirements::CitySignals& cities_;
    std::int32_t m_iDistrictPercentThreshold{};
    std::int32_t m_iMinNumberDistricts{};
    bool m_bAboveThreshold{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
