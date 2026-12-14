#pragma once

#include "c6/geometry.hpp"
#include "c6/requirements/relation.hpp"

namespace c6::found_city { struct World; struct Player; }
namespace c6::plot_yield { struct Rules; }

namespace c6::requirements {

struct ContinentQueries {
    RelationQueries& relations;
    const found_city::World& cities;
    const plot_yield::Rules& terrain;
    std::span<const std::int32_t> alive;

    [[nodiscard]] bool HasCityOnContinent(std::int32_t owner, std::int32_t continent) const;
};

struct CityPercentage {
    std::int32_t minimum_q8 = 256, percentage_q8 = 0;
    bool below = false;
    std::int32_t distance_q8 = 512;
};

class ContinentRequirement : public RelationRequirement {
public:
    ContinentRequirement(PlayerQueries queries, ContinentQueries& data)
        : RelationRequirement(std::move(queries), data.relations), data_(data) {}
protected:
    const found_city::Player* Cities(Int player) const;
    Int CapitalContinent(Int player) const;
    ContinentQueries& data_;
};

class PlayerHasCityOnEmergencyPlotContinent final : public ContinentRequirement {
public:
    // Linux XP2 RVA 0x25c27a0
    PlayerHasCityOnEmergencyPlotContinent(PlayerQueries queries, ContinentQueries& data)
        : ContinentRequirement(std::move(queries), data) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView*);

};

class PlayerAttackedContinent final : public ContinentRequirement {
public:
    // Linux XP2 RVA 0x25bb390
    PlayerAttackedContinent(PlayerQueries queries, ContinentQueries& data)
        : ContinentRequirement(std::move(queries), data) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnWarDeclared(View, View, Int);

};

class PlayerPeacefulOnContinent final : public ContinentRequirement {
public:
    // Linux XP2 RVA 0x25cf910
    PlayerPeacefulOnContinent(PlayerQueries queries, ContinentQueries& data)
        : ContinentRequirement(std::move(queries), data) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPeaceDeclared(View, View);

};

class PlayerCoastalCities final : public ContinentRequirement {
public:
    // Linux XP2 RVA 0x25bc3e0
    PlayerCoastalCities(PlayerQueries queries, ContinentQueries& data, CityPercentage rule = {})
        : ContinentRequirement(std::move(queries), data), rule_(rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityBuilt(const WorkerCityID*);
    void OnCityConquered(Int, const WorkerCityID*);
    void OnCityDestroyed(const WorkerCityID*);
private:
    CityPercentage rule_;

};

class PlayerMountainCities final : public ContinentRequirement {
public:
    // Linux XP2 RVA 0x25cd7b0
    PlayerMountainCities(PlayerQueries queries, ContinentQueries& data, CityPercentage rule = {})
        : ContinentRequirement(std::move(queries), data), rule_(rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityBuilt(const WorkerCityID*);
    void OnCityConquered(Int, const WorkerCityID*);
    void OnCityDestroyed(const WorkerCityID*);
    bool IsMountainWithinXTiles(const Map::Plot&, Int distance) const;
private:
    CityPercentage rule_;

};

class PlayerOnNonHomeContinent final : public ContinentRequirement {
public:
    // Linux XP2 RVA 0x25cf0b0
    PlayerOnNonHomeContinent(PlayerQueries queries, ContinentQueries& data)
        : ContinentRequirement(std::move(queries), data) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityBuilt(const WorkerCityID*);
    void OnCityConquered(Int, const WorkerCityID*);
    void OnCityDestroyed(const WorkerCityID*);

};

class PlayerSharesHomeContinent final : public ContinentRequirement {
public:
    // Linux XP2 RVA 0x25d1160
    PlayerSharesHomeContinent(PlayerQueries queries, ContinentQueries& data)
        : ContinentRequirement(std::move(queries), data) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityBuilt(const WorkerCityID*);
    void OnCityConquered(Int, const WorkerCityID*);
    void OnCityDestroyed(const WorkerCityID*);

};

} // namespace c6::requirements
