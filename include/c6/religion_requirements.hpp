#pragma once

#include "c6/religion.hpp"
#include "c6/requirements.hpp"

#include <optional>

namespace c6::requirements {

struct ReligionCity {
    std::uint32_t id;
    const religion::CityReligion* faith;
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
    const world::Religion& world;
    const religion::GameReligion* game;
    std::int32_t turn;
    std::function<std::optional<std::int32_t>(const Object&)> player_id;
    std::function<const religion::PlayerReligion*(std::int32_t)> player;
    std::function<const ReligionCity*(const Object&)> city;
    std::function<std::optional<ReligionKey>(const Object&)> religion;
    std::function<std::optional<std::int32_t>(const Object&)> belief;
    std::function<std::span<const std::int32_t>(const Object&)> team;
};

class ReligionRequirement : public SimpleRequirement {
public:
    explicit ReligionRequirement(ReligionQueries& queries) : queries_(queries) {}
    ~ReligionRequirement() override;
protected:
    const religion::PlayerReligion* Player(const Object&) const;
    void Listen(Unsubscribe);
    ReligionQueries& queries_;
private:
    Unsubscribe stop_{};
};

class PlayerHasPantheon final : public ReligionRequirement {
public:
    // Linux XP2 RVA 0x2528cb0
    explicit PlayerHasPantheon(ReligionQueries& queries) : ReligionRequirement(queries) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityChangedPantheon(const ReligionCity*, std::int32_t, std::int32_t);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasPantheon
public:
    // XP2 declaration 0x2384d70
    // XP2 declaration 0x2384dd0
    virtual ~PlayerHasPantheon();  // virtual slot 0
    // XP2 declaration 0x2384c80
    static const char * GetTypeName();
    // XP2 declaration 0x2384c90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class CityFollowsPantheon final : public ReligionRequirement {
public:
    // Linux XP2 RVA 0x24fe310
    explicit CityFollowsPantheon(ReligionQueries& queries) : ReligionRequirement(queries) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityChangedPantheon(const ReligionCity*, std::int32_t, std::int32_t);

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityFollowsPantheon
public:
    // XP2 declaration 0x2374c10
    // XP2 declaration 0x2374c70
    virtual ~CityFollowsPantheon();  // virtual slot 0
    // XP2 declaration 0x2374b40
    static const char * GetTypeName();
    // XP2 declaration 0x2374b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class CityFollowsReligion final : public ReligionRequirement {
public:
    // Linux XP2 RVA 0x24fed20
    explicit CityFollowsReligion(ReligionQueries& queries) : ReligionRequirement(queries) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityChangedReligion(const ReligionCity*, std::int32_t, std::int32_t);

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityFollowsReligion
public:
    // XP2 declaration 0x2374e40
    // XP2 declaration 0x2374ea0
    virtual ~CityFollowsReligion();  // virtual slot 0
    // XP2 declaration 0x2374d70
    static const char * GetTypeName();
    // XP2 declaration 0x2374d80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class FoundedNoReligion final : public ReligionRequirement {
public:
    // Linux XP2 RVA 0x250dbb0
    explicit FoundedNoReligion(ReligionQueries& queries) : ReligionRequirement(queries) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnReligionFounded(std::int32_t, std::int32_t);

#if 0 // XP2 scaffold
// GameEffects::Requirements::FoundedNoReligion
public:
    // XP2 declaration 0x2379ce0
    // XP2 declaration 0x2379d40
    virtual ~FoundedNoReligion();  // virtual slot 0
    // XP2 declaration 0x2379c10
    static const char * GetTypeName();
    // XP2 declaration 0x2379c20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerFoundedNoReligion final : public ReligionRequirement {
public:
    // Linux XP2 RVA 0x25bf5f0
    explicit PlayerFoundedNoReligion(ReligionQueries& queries) : ReligionRequirement(queries) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnReligionFounded(std::int32_t, std::int32_t);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerFoundedNoReligion
public:
    // XP2 declaration 0x23bafc0
    // XP2 declaration 0x23bb020
    virtual ~PlayerFoundedNoReligion();  // virtual slot 0
    // XP2 declaration 0x23baef0
    static const char * GetTypeName();
    // XP2 declaration 0x23baf00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerFoundedReligionWithBelief final : public ReligionRequirement {
public:
    // Linux XP2 RVA 0x251da50
    PlayerFoundedReligionWithBelief(ReligionQueries& queries, std::int32_t belief = -1)
        : ReligionRequirement(queries), belief_(belief) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnBeliefAddedToReligion(std::int32_t, std::int32_t, std::int32_t);
private:
    std::int32_t belief_;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerFoundedReligionWithBelief
public:
    // XP2 declaration 0x237f300
    // XP2 declaration 0x237f360
    virtual ~PlayerFoundedReligionWithBelief();  // virtual slot 0
    // XP2 declaration 0x237f1d0
    static const char * GetTypeName();
    // XP2 declaration 0x237f1e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerFoundedOurReligion final : public ReligionRequirement {
public:
    // Linux XP2 RVA 0x251d240
    explicit PlayerFoundedOurReligion(ReligionQueries& queries) : ReligionRequirement(queries) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityChangesReligion(const ReligionCity*, std::int32_t, std::int32_t);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerFoundedOurReligion
public:
    // XP2 declaration 0x237efe0
    // XP2 declaration 0x237f040
    virtual ~PlayerFoundedOurReligion();  // virtual slot 0
    // XP2 declaration 0x237ef10
    static const char * GetTypeName();
    // XP2 declaration 0x237ef20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerMajorityReligionIsOwner final : public ReligionRequirement {
public:
    // Linux XP2 RVA 0x2532f10
    explicit PlayerMajorityReligionIsOwner(ReligionQueries& queries) : ReligionRequirement(queries) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityChangedReligion(const ReligionCity*, std::int32_t, std::int32_t);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerMajorityReligionIsOwner
public:
    // XP2 declaration 0x23874b0
    // XP2 declaration 0x2387510
    virtual ~PlayerMajorityReligionIsOwner();  // virtual slot 0
    // XP2 declaration 0x23873e0
    static const char * GetTypeName();
    // XP2 declaration 0x23873f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerReligionReceived final : public ReligionRequirement {
public:
    // Linux XP2 RVA 0x2536790
    explicit PlayerReligionReceived(ReligionQueries& queries) : ReligionRequirement(queries) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityChangedReligion(const ReligionCity*, std::int32_t, std::int32_t);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerReligionReceived
public:
    // XP2 declaration 0x2388c20
    // XP2 declaration 0x2388c80
    virtual ~PlayerReligionReceived();  // virtual slot 0
    // XP2 declaration 0x2388b50
    static const char * GetTypeName();
    // XP2 declaration 0x2388b60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerReligionNotReceived final : public ReligionRequirement {
public:
    // Linux XP2 RVA 0x2535f80
    PlayerReligionNotReceived(ReligionQueries& queries, std::int32_t founding_delay_q8 = 0)
        : ReligionRequirement(queries), delay_(founding_delay_q8 >> 8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityChangedReligion(const ReligionCity*, std::int32_t, std::int32_t);
private:
    std::int32_t delay_;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerReligionNotReceived
public:
    // XP2 declaration 0x2388930
    // XP2 declaration 0x2388990
    virtual ~PlayerReligionNotReceived();  // virtual slot 0
    // XP2 declaration 0x23887e0
    static const char * GetTypeName();
    // XP2 declaration 0x23887f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerIsReligionFounder final : public ReligionRequirement {
public:
    using ReligionRequirement::ReligionRequirement;
    State Test() override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsReligionFounder
public:
    // XP2 declaration 0x24352c0
    virtual ~PlayerIsReligionFounder();  // virtual slot 0
    // XP2 declaration 0x2530550
    PlayerIsReligionFounder();
    // XP2 declaration 0x2386be0
    static const char * GetTypeName();
    // XP2 declaration 0x2386bf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::requirements
