#pragma once

#include "c6/player_requirements.hpp"

namespace c6::requirements {

struct CitySignals;
struct CityView;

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
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerDistrictThreshold
namespace GameEffects::Requirements {
class PlayerDistrictThreshold : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23ba390
    // XP2 declaration 0x23ba460
    virtual ~PlayerDistrictThreshold();  // virtual slot 0
    // XP2 declaration 0x23b9b10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    int m_iDistrictPercentThreshold;  // offset 0x88
    int m_iMinNumberDistricts;  // offset 0x8c
    bool m_bAboveThreshold;  // offset 0x90
    GameCore::Message::Handle m_OnCityBuilt;  // offset 0x98
    GameCore::Message::Handle m_OnCityDestroyed;  // offset 0xa8
    GameCore::Message::Handle m_OnCityPopulationChanged;  // offset 0xb8
    GameCore::Message::Handle m_OnDistrictConstructed;  // offset 0xc8
};
}
#endif // XP2 scaffold
