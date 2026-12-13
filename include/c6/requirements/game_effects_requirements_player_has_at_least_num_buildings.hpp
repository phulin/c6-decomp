#pragma once

#include "c6/requirements.hpp"

namespace c6::requirements {

class PlayerHasAtLeastNumBuildings : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x251ec60
    PlayerHasAtLeastNumBuildings() = default;
    // Linux XP2 RVA 0x237f530
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_AT_LEAST_NUM_BUILDINGS"; }
private:
    std::int32_t m_Amount{};
    std::int32_t m_eBuilding{};
    Unsubscribe m_OnBuildingConstructed{};
    Unsubscribe m_OnBuildingDestroyed{};
    Unsubscribe m_OnBuildingPillageChanged{};
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasAtLeastNumBuildings
namespace GameEffects::Requirements {
class PlayerHasAtLeastNumBuildings : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237f7e0
    // XP2 declaration 0x237f890
    virtual ~PlayerHasAtLeastNumBuildings();  // virtual slot 0
    // XP2 declaration 0x237f540
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237f550
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x237f8b0
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x237f900
    void OnBuildingChanged(const GameCore::City::Instance * city, GameCore::BuildingTypes eBuilding);
    int m_Amount;  // offset 0x88
    GameCore::BuildingTypes m_eBuilding;  // offset 0x8c
    GameCore::Message::Handle m_OnBuildingConstructed;  // offset 0x90
    GameCore::Message::Handle m_OnBuildingDestroyed;  // offset 0xa0
    GameCore::Message::Handle m_OnBuildingPillageChanged;  // offset 0xb0
};
}
#endif // XP2 scaffold
