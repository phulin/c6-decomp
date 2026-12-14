#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Adjacency_YieldChange : public IProperties {
public:
    std::string m_AdjacentResourceClass{};
    std::string m_ID{};
    bool m_Self{};
    bool m_AdjacentRiver{};
    bool m_AdjacentSeaResource{};
    bool m_AdjacentResource{};
    bool m_AdjacentWonder{};
    bool m_OtherDistrictAdjacent{};
    bool m_AdjacentNaturalWonder{};
    const District* m_DistrictReference{};
    const Feature* m_FeatureReference{};
    const Improvement* m_ImprovementReference{};
    const Civic* m_ObsoleteCivicReference{};
    const Technology* m_ObsoleteTechReference{};
    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};
    const Terrain* m_TerrainReference{};
    const Yield* m_YieldTypeReference{};

    // Linux XP2 RVA 0x2a41360
    [[nodiscard]] const char* GetAdjacentResourceClass() const { return m_AdjacentResourceClass.c_str(); }
    // Linux XP2 RVA 0x2a41400
    [[nodiscard]] const District* GetDistrictReference() const { return m_DistrictReference; }
    // Linux XP2 RVA 0x2a413d0
    [[nodiscard]] const Feature* GetFeatureReference() const { return m_FeatureReference; }
    // Linux XP2 RVA 0x2a414a0
    [[nodiscard]] const char* GetID() const { return m_ID.c_str(); }
    // Linux XP2 RVA 0x2a413e0
    [[nodiscard]] const Improvement* GetImprovementReference() const { return m_ImprovementReference; }
    // Linux XP2 RVA 0x2a41440
    [[nodiscard]] const Civic* GetObsoleteCivicReference() const { return m_ObsoleteCivicReference; }
    // Linux XP2 RVA 0x2a41460
    [[nodiscard]] const Technology* GetObsoleteTechReference() const { return m_ObsoleteTechReference; }
    // Linux XP2 RVA 0x2a41430
    [[nodiscard]] const Civic* GetPrereqCivicReference() const { return m_PrereqCivicReference; }
    // Linux XP2 RVA 0x2a41450
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }
    // Linux XP2 RVA 0x2a413f0
    [[nodiscard]] const Terrain* GetTerrainReference() const { return m_TerrainReference; }
    // Linux XP2 RVA 0x21d5e00
    [[nodiscard]] const Yield* GetYieldTypeReference() const { return m_YieldTypeReference; }
    // Linux XP2 RVA 0x2a413c0
    [[nodiscard]] bool IsAdjacentNaturalWonder() const { return m_AdjacentNaturalWonder; }
    // Linux XP2 RVA 0x2a41350
    [[nodiscard]] bool IsAdjacentResource() const { return m_AdjacentResource; }
    // Linux XP2 RVA 0x2a41330
    [[nodiscard]] bool IsAdjacentRiver() const { return m_AdjacentRiver; }
    // Linux XP2 RVA 0x2a41340
    [[nodiscard]] bool IsAdjacentSeaResource() const { return m_AdjacentSeaResource; }
    // Linux XP2 RVA 0x2a41370
    [[nodiscard]] bool IsAdjacentWonder() const { return m_AdjacentWonder; }
    // Linux XP2 RVA 0x2a41380
    [[nodiscard]] bool IsOtherDistrictAdjacent() const { return m_OtherDistrictAdjacent; }
    // Linux XP2 RVA 0x2a41320
    [[nodiscard]] bool IsSelf() const { return m_Self; }

    std::int32_t m_TilesRequired{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2a41410
    [[nodiscard]] std::int32_t GetTilesRequired() const { return m_TilesRequired; }
    // Linux XP2 RVA 0x2a41310
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

};
}
