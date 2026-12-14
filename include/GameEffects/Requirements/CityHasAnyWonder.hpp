#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/City.hpp"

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

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace c6::requirements
