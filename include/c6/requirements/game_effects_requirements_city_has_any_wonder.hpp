#pragma once

#include "c6/city_requirements.hpp"

namespace c6 { struct BuildingDefinition; }

namespace c6::requirements {

class CityHasAnyWonder : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x24ff560
    CityHasAnyWonder() = default;
    // Linux XP2 RVA 0x2375030
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_CITY_HAS_ANY_WONDER"; }
    ~CityHasAnyWonder() override;
    void Bind(CityQueries&, std::span<const BuildingDefinition>);
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnBuildingConstructed(const CityView&, std::int32_t);
    void OnBuildingDestroyed(const CityView&, std::int32_t);
private:
    const CityView* Subject() const;
    void Disconnect();
    const CityQueries* queries_ = nullptr;
    std::span<const BuildingDefinition> buildings_{};
    Unsubscribe m_OnBuildingConstructedHandle{};
    Unsubscribe m_OnBuildingDestroyedHandle{};
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasAnyWonder
namespace GameEffects::Requirements {
class CityHasAnyWonder : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2375180
    // XP2 declaration 0x2375200
    virtual ~CityHasAnyWonder();  // virtual slot 0
    // XP2 declaration 0x2375040
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    GameCore::Message::Handle m_OnBuildingConstructedHandle;  // offset 0x88
    GameCore::Message::Handle m_OnBuildingDestroyedHandle;  // offset 0x98
};
}
#endif // XP2 scaffold
