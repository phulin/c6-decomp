#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/City.hpp"
#include "GameEffects/Requirements/Resource.hpp"

namespace GameEffects::Requirements {

class CityHasResourceTypeImproved : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x25026a0
    CityHasResourceTypeImproved() = default;
    // Linux XP2 RVA 0x23767d0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_CITY_HAS_RESOURCE_TYPE_IMPROVED"; }
    ~CityHasResourceTypeImproved() override;
    void Bind(Simulation::Requirements::CityQueries&, Simulation::Requirements::ResourceQueries&);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerResourcesChanged(const Simulation::Requirements::PlayerView*, std::int32_t);
    void OnCityChanged(const Simulation::Requirements::CityView*);
    void OnPlotChanged(const GameCore::Map::IInstance::Plot*);
    void OnImprovementConstructedOrDestroyed(const Simulation::PlotYield::Plot*);
private:
    const Simulation::Requirements::CityView* Subject() const;
    void Disconnect();
    const Simulation::Requirements::CityQueries* queries_ = nullptr;
    Simulation::Requirements::ResourceQueries* resources_ = nullptr;
    std::int32_t m_ResourceType{};
    Simulation::Requirements::Unsubscribe m_OnPlayerResourcesChangedHandle{};
    Simulation::Requirements::Unsubscribe m_OnPlotAnnexedHandle{};
    Simulation::Requirements::Unsubscribe m_OnCityBuiltHandle{};
    Simulation::Requirements::Unsubscribe m_OnCityDestroyedHandle{};
    Simulation::Requirements::Unsubscribe m_ImprovementConstructedEventHandle{};
    Simulation::Requirements::Unsubscribe m_ImprovementDestroyedEventHandle{};
    Simulation::Requirements::Unsubscribe m_ImprovementPillagedEventHandle{};
    Simulation::Requirements::Unsubscribe m_ImprovementRepairedEventHandle{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
