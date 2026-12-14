#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/City.hpp"
#include "GameEffects/Requirements/Resource.hpp"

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
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace c6::requirements
