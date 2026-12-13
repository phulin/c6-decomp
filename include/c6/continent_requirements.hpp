#pragma once

#include "c6/geometry.hpp"
#include "c6/relation_requirements.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent
public:
    // XP2 declaration 0x23bc8c0
    // XP2 declaration 0x23bc920
    virtual ~PlayerHasCityOnEmergencyPlotContinent();  // virtual slot 0
    // XP2 declaration 0x23bc7f0
    static const char * GetTypeName();
    // XP2 declaration 0x23bc800
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerAttackedContinent final : public ContinentRequirement {
public:
    // Linux XP2 RVA 0x25bb390
    PlayerAttackedContinent(PlayerQueries queries, ContinentQueries& data)
        : ContinentRequirement(std::move(queries), data) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnWarDeclared(View, View, Int);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAttackedContinent
public:
    // XP2 declaration 0x23b7fe0
    // XP2 declaration 0x23b8040
    virtual ~PlayerAttackedContinent();  // virtual slot 0
    // XP2 declaration 0x23b7f10
    static const char * GetTypeName();
    // XP2 declaration 0x23b7f20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // No separate body
    void OnPeaceDeclared(const GameEffects::PlayerReference &, const GameEffects::PlayerReference &);
#endif // XP2 scaffold
};

class PlayerPeacefulOnContinent final : public ContinentRequirement {
public:
    // Linux XP2 RVA 0x25cf910
    PlayerPeacefulOnContinent(PlayerQueries queries, ContinentQueries& data)
        : ContinentRequirement(std::move(queries), data) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPeaceDeclared(View, View);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerPeacefulOnContinent
public:
    // XP2 declaration 0x23c25b0
    // XP2 declaration 0x23c2610
    virtual ~PlayerPeacefulOnContinent();  // virtual slot 0
    // XP2 declaration 0x23c24e0
    static const char * GetTypeName();
    // XP2 declaration 0x23c24f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerCoastalCities
public:
    // XP2 declaration 0x23b87f0
    // XP2 declaration 0x23b88c0
    virtual ~PlayerCoastalCities();  // virtual slot 0
    // XP2 declaration 0x23b8490
    static const char * GetTypeName();
    // XP2 declaration 0x23b84a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerMountainCities
public:
    // XP2 declaration 0x23c1220
    // XP2 declaration 0x23c12f0
    virtual ~PlayerMountainCities();  // virtual slot 0
    // XP2 declaration 0x23c0e60
    static const char * GetTypeName();
    // XP2 declaration 0x23c0e70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerOnNonHomeContinent
public:
    // XP2 declaration 0x23c20d0
    // XP2 declaration 0x23c21a0
    virtual ~PlayerOnNonHomeContinent();  // virtual slot 0
    // XP2 declaration 0x23c1e70
    static const char * GetTypeName();
    // XP2 declaration 0x23c1e80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerSharesHomeContinent
public:
    // XP2 declaration 0x23c3130
    // XP2 declaration 0x23c3200
    virtual ~PlayerSharesHomeContinent();  // virtual slot 0
    // XP2 declaration 0x23c2ed0
    static const char * GetTypeName();
    // XP2 declaration 0x23c2ee0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::requirements
