#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Player.hpp"

namespace c6::requirements {

struct CitySignals;
struct CityView;

// Linux XP2 RVA 0x23ba390
// Linux XP2 RVA 0x23ba460
class PlayerDistrictThreshold : public PlayerRequirement {
public:
    // Linux XP2 RVA 0x25be4d0
    PlayerDistrictThreshold(PlayerQueries queries, CitySignals& cities)
        : PlayerRequirement(std::move(queries)), cities_(cities) {}
    // Linux XP2 RVA 0x23b9b00
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_DISTRICT_THRESHOLD"; }
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityBuilt(const CityView&);
    void OnCityDestroyed(const CityView&);
    void OnCityPopulationChanged(const CityView&, std::int32_t);
    void OnDistrictConstructed(std::int32_t city_owner);
private:
    CitySignals& cities_;
    std::int32_t m_iDistrictPercentThreshold{};
    std::int32_t m_iMinNumberDistricts{};
    bool m_bAboveThreshold{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace c6::requirements
