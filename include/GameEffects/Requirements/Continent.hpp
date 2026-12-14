#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Map/IInstance.hpp"
#include "GameEffects/Requirements/Relation.hpp"

namespace GameCore::City { struct Placement; }
namespace Simulation::FoundCity { struct Player; }
namespace GameCore::Map::Improvement { struct Yields; }

namespace Simulation::Requirements {

struct ContinentQueries {
    RelationQueries& relations;
    const GameCore::City::Placement& cities;
    const GameCore::Map::Improvement::Yields& terrain;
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
    const FoundCity::Player* Cities(Int player) const;
    Int CapitalContinent(Int player) const;
    ContinentQueries& data_;
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bc8c0
// Linux XP2 RVA 0x23bc920
class PlayerHasCityOnEmergencyPlotContinent final : public Simulation::Requirements::ContinentRequirement {
public:
    // Linux XP2 RVA 0x25c27a0
    PlayerHasCityOnEmergencyPlotContinent(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::ContinentQueries& data)
        : Simulation::Requirements::ContinentRequirement(std::move(queries), data) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerTurnStart(const Simulation::Requirements::PlayerView*);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b7fe0
// Linux XP2 RVA 0x23b8040
class PlayerAttackedContinent final : public Simulation::Requirements::ContinentRequirement {
public:
    // Linux XP2 RVA 0x25bb390
    PlayerAttackedContinent(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::ContinentQueries& data)
        : Simulation::Requirements::ContinentRequirement(std::move(queries), data) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnWarDeclared(View, View, Int);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c25b0
// Linux XP2 RVA 0x23c2610
class PlayerPeacefulOnContinent final : public Simulation::Requirements::ContinentRequirement {
public:
    // Linux XP2 RVA 0x25cf910
    PlayerPeacefulOnContinent(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::ContinentQueries& data)
        : Simulation::Requirements::ContinentRequirement(std::move(queries), data) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPeaceDeclared(View, View);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b87f0
// Linux XP2 RVA 0x23b88c0
class PlayerCoastalCities final : public Simulation::Requirements::ContinentRequirement {
public:
    // Linux XP2 RVA 0x25bc3e0
    PlayerCoastalCities(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::ContinentQueries& data, Simulation::Requirements::CityPercentage rule = {})
        : Simulation::Requirements::ContinentRequirement(std::move(queries), data), rule_(rule) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityBuilt(const Simulation::WorkerCityID*);
    void OnCityConquered(Int, const Simulation::WorkerCityID*);
    void OnCityDestroyed(const Simulation::WorkerCityID*);
private:
    Simulation::Requirements::CityPercentage rule_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c1220
// Linux XP2 RVA 0x23c12f0
class PlayerMountainCities final : public Simulation::Requirements::ContinentRequirement {
public:
    // Linux XP2 RVA 0x25cd7b0
    PlayerMountainCities(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::ContinentQueries& data, Simulation::Requirements::CityPercentage rule = {})
        : Simulation::Requirements::ContinentRequirement(std::move(queries), data), rule_(rule) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityBuilt(const Simulation::WorkerCityID*);
    void OnCityConquered(Int, const Simulation::WorkerCityID*);
    void OnCityDestroyed(const Simulation::WorkerCityID*);
    bool IsMountainWithinXTiles(const GameCore::Map::IInstance::Plot&, Int distance) const;
private:
    Simulation::Requirements::CityPercentage rule_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c20d0
// Linux XP2 RVA 0x23c21a0
class PlayerOnNonHomeContinent final : public Simulation::Requirements::ContinentRequirement {
public:
    // Linux XP2 RVA 0x25cf0b0
    PlayerOnNonHomeContinent(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::ContinentQueries& data)
        : Simulation::Requirements::ContinentRequirement(std::move(queries), data) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityBuilt(const Simulation::WorkerCityID*);
    void OnCityConquered(Int, const Simulation::WorkerCityID*);
    void OnCityDestroyed(const Simulation::WorkerCityID*);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c3130
// Linux XP2 RVA 0x23c3200
class PlayerSharesHomeContinent final : public Simulation::Requirements::ContinentRequirement {
public:
    // Linux XP2 RVA 0x25d1160
    PlayerSharesHomeContinent(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::ContinentQueries& data)
        : Simulation::Requirements::ContinentRequirement(std::move(queries), data) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityBuilt(const Simulation::WorkerCityID*);
    void OnCityConquered(Int, const Simulation::WorkerCityID*);
    void OnCityDestroyed(const Simulation::WorkerCityID*);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
