#pragma once

#include "c6/requirements.hpp"

namespace c6::requirements {

class PlayerDistrictThreshold : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x25be4d0
    PlayerDistrictThreshold() = default;
    // Linux XP2 RVA 0x23b9b00
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_DISTRICT_THRESHOLD"; }
private:
    std::int32_t m_iDistrictPercentThreshold{};
    std::int32_t m_iMinNumberDistricts{};
    bool m_bAboveThreshold{};
    Unsubscribe m_OnCityBuilt{};
    Unsubscribe m_OnCityDestroyed{};
    Unsubscribe m_OnCityPopulationChanged{};
    Unsubscribe m_OnDistrictConstructed{};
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
    // XP2 declaration 0x23b9b20
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x23ba480
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x23ba540
    void OnCityBuilt(GameCore::City::Instance * city);
    // XP2 declaration 0x23ba590
    void OnCityDestroyed(const GameCore::City::Instance * city);
    // XP2 declaration 0x23ba5e0
    void OnCityPopulationChanged(const GameCore::City::Instance * city, int change);
    // XP2 declaration 0x23ba630
    void OnDistrictConstructed(const GameEffects::DistrictReference & district);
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
