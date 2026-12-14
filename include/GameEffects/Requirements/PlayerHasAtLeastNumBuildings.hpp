#pragma once

#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace c6::found_city { struct Record; }

namespace c6::requirements {

struct Scenario;

class PlayerHasAtLeastNumBuildings : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x251ec60
    PlayerHasAtLeastNumBuildings() = default;
    // Linux XP2 RVA 0x237f530
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_AT_LEAST_NUM_BUILDINGS"; }
    explicit PlayerHasAtLeastNumBuildings(Scenario& data) : data_(&data) {}
    static void GetTypeInfo(GameEffects::TypeInfo&);
    ~PlayerHasAtLeastNumBuildings() override;
    bool OnInitialize(const c6::requirements::Parameters&) override;
    c6::requirements::State Test() override;
private:
    c6::requirements::Scenario* data_ = nullptr;
    std::int32_t m_Amount{};
    std::int32_t m_eBuilding{};
    Unsubscribe m_OnBuildingConstructed{};
    Unsubscribe m_OnBuildingDestroyed{};
    Unsubscribe m_OnBuildingPillageChanged{};
    void OnBuildingChanged(const found_city::Record* city, int);
};

} // namespace c6::requirements
