#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

#include <optional>

namespace Simulation::Requirements {

struct ReligionCity {
    std::uint32_t id;
    const GameCore::City::Religion* faith;
};

struct ReligionKey {
    std::int32_t founder, type;
};

struct ReligionSignals {
    Signal<const ReligionCity*, std::int32_t, std::int32_t> pantheon, conversion;
    Signal<std::int32_t, std::int32_t> founded;
    Signal<std::int32_t, std::int32_t, std::int32_t> belief_added;
};

// Resolve modifier interfaces separately from the live player lookup.
// A missing team or one with no live members supplies an empty span.
struct ReligionQueries {
    ReligionSignals& signals;
    const World::Religion& world;
    const GameCore::Game::Religion* game;
    std::int32_t turn;
    std::function<std::optional<std::int32_t>(const Object&)> player_id;
    std::function<const GameCore::Player::Religion*(std::int32_t)> player;
    std::function<const ReligionCity*(const Object&)> city;
    std::function<std::optional<ReligionKey>(const Object&)> religion;
    std::function<std::optional<std::int32_t>(const Object&)> belief;
    std::function<std::span<const std::int32_t>(const Object&)> team;
};

class ReligionRequirement : public GameEffects::Requirements::SimpleRequirement {
public:
    explicit ReligionRequirement(ReligionQueries& queries) : queries_(queries) {}
    ~ReligionRequirement() override;
protected:
    const GameCore::Player::Religion* Player(const Object&) const;
    void Listen(Unsubscribe);
    ReligionQueries& queries_;
private:
    Unsubscribe stop_{};
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2384d70
// Linux XP2 RVA 0x2384dd0
class PlayerHasPantheon final : public Simulation::Requirements::ReligionRequirement {
public:
    // Linux XP2 RVA 0x2528cb0
    explicit PlayerHasPantheon(Simulation::Requirements::ReligionQueries& queries) : Simulation::Requirements::ReligionRequirement(queries) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityChangedPantheon(const Simulation::Requirements::ReligionCity*, std::int32_t, std::int32_t);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2374c10
// Linux XP2 RVA 0x2374c70
class CityFollowsPantheon final : public Simulation::Requirements::ReligionRequirement {
public:
    // Linux XP2 RVA 0x24fe310
    explicit CityFollowsPantheon(Simulation::Requirements::ReligionQueries& queries) : Simulation::Requirements::ReligionRequirement(queries) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityChangedPantheon(const Simulation::Requirements::ReligionCity*, std::int32_t, std::int32_t);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2374e40
// Linux XP2 RVA 0x2374ea0
class CityFollowsReligion final : public Simulation::Requirements::ReligionRequirement {
public:
    // Linux XP2 RVA 0x24fed20
    explicit CityFollowsReligion(Simulation::Requirements::ReligionQueries& queries) : Simulation::Requirements::ReligionRequirement(queries) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityChangedReligion(const Simulation::Requirements::ReligionCity*, std::int32_t, std::int32_t);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2379ce0
// Linux XP2 RVA 0x2379d40
class FoundedNoReligion final : public Simulation::Requirements::ReligionRequirement {
public:
    // Linux XP2 RVA 0x250dbb0
    explicit FoundedNoReligion(Simulation::Requirements::ReligionQueries& queries) : Simulation::Requirements::ReligionRequirement(queries) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnReligionFounded(std::int32_t, std::int32_t);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23bafc0
// Linux XP2 RVA 0x23bb020
class PlayerFoundedNoReligion final : public Simulation::Requirements::ReligionRequirement {
public:
    // Linux XP2 RVA 0x25bf5f0
    explicit PlayerFoundedNoReligion(Simulation::Requirements::ReligionQueries& queries) : Simulation::Requirements::ReligionRequirement(queries) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnReligionFounded(std::int32_t, std::int32_t);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x237f300
// Linux XP2 RVA 0x237f360
class PlayerFoundedReligionWithBelief final : public Simulation::Requirements::ReligionRequirement {
public:
    // Linux XP2 RVA 0x251da50
    PlayerFoundedReligionWithBelief(Simulation::Requirements::ReligionQueries& queries, std::int32_t belief = -1)
        : Simulation::Requirements::ReligionRequirement(queries), belief_(belief) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnBeliefAddedToReligion(std::int32_t, std::int32_t, std::int32_t);
private:
    std::int32_t belief_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x237efe0
// Linux XP2 RVA 0x237f040
class PlayerFoundedOurReligion final : public Simulation::Requirements::ReligionRequirement {
public:
    // Linux XP2 RVA 0x251d240
    explicit PlayerFoundedOurReligion(Simulation::Requirements::ReligionQueries& queries) : Simulation::Requirements::ReligionRequirement(queries) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityChangesReligion(const Simulation::Requirements::ReligionCity*, std::int32_t, std::int32_t);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23874b0
// Linux XP2 RVA 0x2387510
class PlayerMajorityReligionIsOwner final : public Simulation::Requirements::ReligionRequirement {
public:
    // Linux XP2 RVA 0x2532f10
    explicit PlayerMajorityReligionIsOwner(Simulation::Requirements::ReligionQueries& queries) : Simulation::Requirements::ReligionRequirement(queries) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityChangedReligion(const Simulation::Requirements::ReligionCity*, std::int32_t, std::int32_t);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2388c20
// Linux XP2 RVA 0x2388c80
class PlayerReligionReceived final : public Simulation::Requirements::ReligionRequirement {
public:
    // Linux XP2 RVA 0x2536790
    explicit PlayerReligionReceived(Simulation::Requirements::ReligionQueries& queries) : Simulation::Requirements::ReligionRequirement(queries) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityChangedReligion(const Simulation::Requirements::ReligionCity*, std::int32_t, std::int32_t);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2388930
// Linux XP2 RVA 0x2388990
class PlayerReligionNotReceived final : public Simulation::Requirements::ReligionRequirement {
public:
    // Linux XP2 RVA 0x2535f80
    PlayerReligionNotReceived(Simulation::Requirements::ReligionQueries& queries, std::int32_t founding_delay_q8 = 0)
        : Simulation::Requirements::ReligionRequirement(queries), delay_(founding_delay_q8 >> 8) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityChangedReligion(const Simulation::Requirements::ReligionCity*, std::int32_t, std::int32_t);
private:
    std::int32_t delay_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x24352c0
class PlayerIsReligionFounder final : public Simulation::Requirements::ReligionRequirement {
public:
    using Simulation::Requirements::ReligionRequirement::ReligionRequirement;
    GameEffects::RequirementState Test() override;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2530550
    static void Construct();
};

} // namespace GameEffects::Requirements
