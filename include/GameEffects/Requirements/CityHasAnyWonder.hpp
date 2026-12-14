#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/City.hpp"

namespace Simulation { struct BuildingDefinition; }

namespace GameEffects::Requirements {

class CityHasAnyWonder : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x24ff560
    CityHasAnyWonder() = default;
    // Linux XP2 RVA 0x2375030
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_CITY_HAS_ANY_WONDER"; }
    ~CityHasAnyWonder() override;
    void Bind(Simulation::Requirements::CityQueries&, std::span<const Simulation::BuildingDefinition>);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnBuildingConstructed(const Simulation::Requirements::CityView&, std::int32_t);
    void OnBuildingDestroyed(const Simulation::Requirements::CityView&, std::int32_t);
private:
    const Simulation::Requirements::CityView* Subject() const;
    void Disconnect();
    const Simulation::Requirements::CityQueries* queries_ = nullptr;
    std::span<const Simulation::BuildingDefinition> buildings_{};
    Simulation::Requirements::Unsubscribe m_OnBuildingConstructedHandle{};
    Simulation::Requirements::Unsubscribe m_OnBuildingDestroyedHandle{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
