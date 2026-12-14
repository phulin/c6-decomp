#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/city.hpp"
#include "c6/requirements/resource.hpp"

namespace c6::requirements {

class CityHasResourceTypeImproved : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x25026a0
    CityHasResourceTypeImproved() = default;
    // Linux XP2 RVA 0x23767d0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_CITY_HAS_RESOURCE_TYPE_IMPROVED"; }
    ~CityHasResourceTypeImproved() override;
    void Bind(CityQueries&, ResourceQueries&);
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerResourcesChanged(const PlayerView*, std::int32_t);
    void OnCityChanged(const CityView*);
    void OnPlotChanged(const Map::Plot*);
    void OnImprovementConstructedOrDestroyed(const plot_yield::Plot*);
private:
    const CityView* Subject() const;
    void Disconnect();
    const CityQueries* queries_ = nullptr;
    ResourceQueries* resources_ = nullptr;
    std::int32_t m_ResourceType{};
    Unsubscribe m_OnPlayerResourcesChangedHandle{};
    Unsubscribe m_OnPlotAnnexedHandle{};
    Unsubscribe m_OnCityBuiltHandle{};
    Unsubscribe m_OnCityDestroyedHandle{};
    Unsubscribe m_ImprovementConstructedEventHandle{};
    Unsubscribe m_ImprovementDestroyedEventHandle{};
    Unsubscribe m_ImprovementPillagedEventHandle{};
    Unsubscribe m_ImprovementRepairedEventHandle{};

public:
    // XP2 declaration 0x23767e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2376cc0
    // XP2 declaration 0x2376e30
    void Destruct();
};

} // namespace c6::requirements
