#pragma once

#include "c6/city_requirements.hpp"
#include "c6/resource_requirements.hpp"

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
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasResourceTypeImproved
namespace GameEffects::Requirements {
class CityHasResourceTypeImproved : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2376cc0
    // XP2 declaration 0x2376e30
    virtual ~CityHasResourceTypeImproved();  // virtual slot 0
    // XP2 declaration 0x23767e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    GameCore::ResourceTypes m_ResourceType;  // offset 0x88
    GameCore::Message::Handle m_OnPlayerResourcesChangedHandle;  // offset 0x90
    GameCore::Message::Handle m_OnPlotAnnexedHandle;  // offset 0xa0
    GameCore::Message::Handle m_OnCityBuiltHandle;  // offset 0xb0
    GameCore::Message::Handle m_OnCityDestroyedHandle;  // offset 0xc0
    GameCore::Message::Handle m_ImprovementConstructedEventHandle;  // offset 0xd0
    GameCore::Message::Handle m_ImprovementDestroyedEventHandle;  // offset 0xe0
    GameCore::Message::Handle m_ImprovementPillagedEventHandle;  // offset 0xf0
    GameCore::Message::Handle m_ImprovementRepairedEventHandle;  // offset 0x100
};
}
#endif // XP2 scaffold
