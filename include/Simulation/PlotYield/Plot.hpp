#pragma once

#include "GameCore/Map/Improvement/Instance.hpp"
#include "Simulation/PlotYield/PropertyMap.hpp"
#include "Simulation/PlotYield/Types.hpp"
#include <memory>

namespace GameCore::AI { struct ValueManager; }
namespace GameCore::Map::River { struct Instance; }
namespace GameEffects { struct PlotYieldData; }
namespace Simulation::PlotYield { struct DistrictState; }

namespace Simulation::PlotYield {

inline constexpr Hash root_properties = 0x7be9ccd7, improvement_properties = 0xd9a34c75,
    yield_changes = 0x877b95f0, directions = static_cast<Hash>(GameCore::Map::Improvement::Properties::Types::Directions);

struct Plot {
    std::int8_t owner = -1;
    std::uint32_t city_id = 0xffffffff;
    const DistrictState* district = nullptr;
    std::int16_t wonder = -1, terrain = -1, feature = -1, resource = -1, improvement = -1;
    std::int16_t appeal = 0;
    bool impassable = false, pillaged = false, river = false;
    const GameCore::Map::River::Instance* floodplain_river = nullptr;
    const GameEffects::PlotYieldData* effects = nullptr;
    std::shared_ptr<PropertyMap> properties{};
    Index continent = -1;
    bool rough_feature = false, feature_volatile = false;

    [[nodiscard]] Index GetTerrainType() const;
    [[nodiscard]] Index GetOwner() const;
    [[nodiscard]] bool IsOwned() const;
    [[nodiscard]] Index GetWonderType() const;
    [[nodiscard]] bool IsInternalOnlyDistrict(const GameCore::AI::ValueManager&) const;
    [[nodiscard]] bool IsHills(const GameCore::AI::ValueManager&) const;
    [[nodiscard]] bool IsFlatlands(const GameCore::AI::ValueManager&) const;
    [[nodiscard]] bool IsOpenGround(const GameCore::AI::ValueManager&) const;
    [[nodiscard]] bool IsRoughGround(const GameCore::AI::ValueManager&) const;
    [[nodiscard]] bool IsCanyon() const;
    [[nodiscard]] bool IsAllowImpassableMovement() const;
    [[nodiscard]] bool HasSpecialImprovement() const;
    [[nodiscard]] bool IsForcedWorkedState() const;
    [[nodiscard]] bool IsKindOf(Hash type) const;
    void SetFeatureAsVolatile(bool);

    [[nodiscard]] static bool IsFinalKindOf(Hash type);
    [[nodiscard]] const PropertyMap& GetDynamicProperties() const;
    [[nodiscard]] const PropertyMap& GetDynamicProperties(Hash key) const;
    [[nodiscard]] PropertyMap& EditDynamicProperties();
    [[nodiscard]] PropertyMap* EditDynamicProperties(Hash key);

    [[nodiscard]] Index GetCachedAppeal() const;
    void SetAppeal(Index value);
    [[nodiscard]] Index GetContinentType() const;
    [[nodiscard]] Index GetImprovementType() const;
    [[nodiscard]] bool IsImprovementPillaged() const;
    [[nodiscard]] bool IsGoodyHut(const GameCore::AI::ValueManager&) const;
    [[nodiscard]] bool IsGoodyNotify(const GameCore::AI::ValueManager& defs) const;

    [[nodiscard]] Index GetDistrictType() const;
    [[nodiscard]] bool IsDistrictComplete() const;
    [[nodiscard]] bool IsDistrictPillaged() const;
    [[nodiscard]] bool IsCity(const GameCore::AI::ValueManager& defs) const;
    [[nodiscard]] bool IsWater(const GameCore::AI::ValueManager& defs) const;
    [[nodiscard]] bool IsNaturalWonder(const GameCore::AI::ValueManager& defs) const;
};

} // namespace Simulation::PlotYield
