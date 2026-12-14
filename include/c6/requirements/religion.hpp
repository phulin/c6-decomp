#pragma once

#include "c6/religion/religion.hpp"
#include "c6/requirements/requirements.hpp"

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

};

class CityFollowsPantheon final : public ReligionRequirement {
public:
    // Linux XP2 RVA 0x24fe310
    explicit CityFollowsPantheon(ReligionQueries& queries) : ReligionRequirement(queries) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityChangedPantheon(const ReligionCity*, std::int32_t, std::int32_t);

};

class CityFollowsReligion final : public ReligionRequirement {
public:
    // Linux XP2 RVA 0x24fed20
    explicit CityFollowsReligion(ReligionQueries& queries) : ReligionRequirement(queries) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityChangedReligion(const ReligionCity*, std::int32_t, std::int32_t);

};

class FoundedNoReligion final : public ReligionRequirement {
public:
    // Linux XP2 RVA 0x250dbb0
    explicit FoundedNoReligion(ReligionQueries& queries) : ReligionRequirement(queries) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnReligionFounded(std::int32_t, std::int32_t);

};

class PlayerFoundedNoReligion final : public ReligionRequirement {
public:
    // Linux XP2 RVA 0x25bf5f0
    explicit PlayerFoundedNoReligion(ReligionQueries& queries) : ReligionRequirement(queries) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnReligionFounded(std::int32_t, std::int32_t);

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

};

class PlayerFoundedOurReligion final : public ReligionRequirement {
public:
    // Linux XP2 RVA 0x251d240
    explicit PlayerFoundedOurReligion(ReligionQueries& queries) : ReligionRequirement(queries) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityChangesReligion(const ReligionCity*, std::int32_t, std::int32_t);

};

class PlayerMajorityReligionIsOwner final : public ReligionRequirement {
public:
    // Linux XP2 RVA 0x2532f10
    explicit PlayerMajorityReligionIsOwner(ReligionQueries& queries) : ReligionRequirement(queries) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityChangedReligion(const ReligionCity*, std::int32_t, std::int32_t);

};

class PlayerReligionReceived final : public ReligionRequirement {
public:
    // Linux XP2 RVA 0x2536790
    explicit PlayerReligionReceived(ReligionQueries& queries) : ReligionRequirement(queries) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityChangedReligion(const ReligionCity*, std::int32_t, std::int32_t);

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

};

class PlayerIsReligionFounder final : public ReligionRequirement {
public:
    using ReligionRequirement::ReligionRequirement;
    State Test() override;

};

} // namespace c6::requirements
