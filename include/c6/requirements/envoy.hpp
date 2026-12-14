#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/relation.hpp"

namespace c6::influence { struct EnvoyOrders; }
namespace c6::stats { struct Stats; }

namespace c6::requirements {

struct EnvoyQueries {
    using Int = std::int32_t;
    RelationQueries& world;
    const influence::EnvoyOrders& orders;
    std::function<const stats::Stats*(Int)> statistics{};
    // From the configured leader's type hash to its inherited leader's collection index.
    std::function<std::optional<Int>(std::uint32_t)> inherited_leader{};
    Signal<const PlayerView&, const PlayerView&, Int, Int, bool> token{};
    Signal<const PlayerView*, bool> disabled{};

    [[nodiscard]] bool HasConqueredMinor(Int subject) const;
    [[nodiscard]] bool HasActiveDOWOnMinor(Int subject) const;
};

class EnvoyRequirement : public RelationRequirement {
public:
    EnvoyRequirement(PlayerQueries queries, EnvoyQueries& envoys)
        : RelationRequirement(std::move(queries), envoys.world), envoys_(envoys) {}
protected:
    EnvoyQueries& envoys_;
};

class PlayerHasGivenInfluenceTokens final : public EnvoyRequirement {
public:
    // Linux XP2 RVA 0x25c49e0
    PlayerHasGivenInfluenceTokens(PlayerQueries queries, EnvoyQueries& envoys, Int minimum_q8 = 0)
        : EnvoyRequirement(std::move(queries), envoys), minimum_(minimum_q8 >> 8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerGaveInfluenceToken(View, View);
private:
    Int minimum_;

public:
    // XP2 declaration 0x23bd270
    static const char * GetTypeName();
    // XP2 declaration 0x23bd280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23bd3c0
    // XP2 declaration 0x23bd420
    void Destruct();
};

class PlayerIsSuzerain final : public EnvoyRequirement {
public:
    // Linux XP2 RVA 0x25cc710
    PlayerIsSuzerain(PlayerQueries queries, EnvoyQueries& envoys)
        : EnvoyRequirement(std::move(queries), envoys) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerGaveInfluenceToken(View, View);
    void OnAllianceChanged(Int, Int);

public:
    // XP2 declaration 0x23c0610
    static const char * GetTypeName();
    // XP2 declaration 0x23c0620
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c0870
    // XP2 declaration 0x23c0940
    void Destruct();
};

class PlayerIsSuzerainBonusEnabled final : public EnvoyRequirement {
public:
    // Linux XP2 RVA 0x26334a0
    PlayerIsSuzerainBonusEnabled(PlayerQueries queries, EnvoyQueries& envoys)
        : EnvoyRequirement(std::move(queries), envoys) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerSuzerainUniqueBonusDisableChanged(const PlayerView*, bool);

public:
    // XP2 declaration 0x23f3c50
    static const char * GetTypeName();
    // XP2 declaration 0x23f3c60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f3d20
    // XP2 declaration 0x23f3d80
    void Destruct();
};

class PlayerIsSuzerainXType final : public EnvoyRequirement {
public:
    // Linux XP2 RVA 0x25ccf70
    PlayerIsSuzerainXType(PlayerQueries queries, EnvoyQueries& envoys, Int leader, Int amount_q8 = 0)
        : EnvoyRequirement(std::move(queries), envoys), leader_(leader), amount_(amount_q8 >> 8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerGaveInfluenceToken(View, View);
private:
    Int leader_, amount_;

public:
    // XP2 declaration 0x23c0b00
    static const char * GetTypeName();
    // XP2 declaration 0x23c0b10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c0c90
    // XP2 declaration 0x23c0d00
    void Destruct();
};

struct WarCountBounds {
    std::int32_t lower_q8 = 0, upper_q8 = 0;
    bool no_lower = false, no_upper = false;
};

class PlayerCityStateProtector final : public EnvoyRequirement {
public:
    // Linux XP2 RVA 0x2517d20
    PlayerCityStateProtector(PlayerQueries queries, EnvoyQueries& envoys, WarCountBounds bounds = {})
        : EnvoyRequirement(std::move(queries), envoys), bounds_(bounds) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTurnStarted(View);
private:
    WarCountBounds bounds_;

public:
    // XP2 declaration 0x237c360
    static const char * GetTypeName();
    // XP2 declaration 0x237c370
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237c560
    // XP2 declaration 0x237c5c0
    void Destruct();
};

class PlayerCompetingMinors final : public EnvoyRequirement {
public:
    // Linux XP2 RVA 0x25bcc40
    PlayerCompetingMinors(PlayerQueries queries, EnvoyQueries& envoys, Int percent_q8 = 0)
        : EnvoyRequirement(std::move(queries), envoys), percent_(percent_q8 >> 8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerGaveInfluenceToken(View, View, Int);
private:
    Int percent_;

public:
    // XP2 declaration 0x23b8c20
    static const char * GetTypeName();
    // XP2 declaration 0x23b8c30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b8d70
    // XP2 declaration 0x23b8dd0
    void Destruct();
};

class PlayerNotCompetingMinors final : public EnvoyRequirement {
public:
    // Linux XP2 RVA 0x25ce010
    PlayerNotCompetingMinors(PlayerQueries queries, EnvoyQueries& envoys)
        : EnvoyRequirement(std::move(queries), envoys) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerGaveInfluenceToken(View, View, Int);

public:
    // XP2 declaration 0x23c1700
    static const char * GetTypeName();
    // XP2 declaration 0x23c1710
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c17d0
    // XP2 declaration 0x23c1830
    void Destruct();
};

class PlayerConqueringAllyingMinors final : public EnvoyRequirement {
public:
    // Linux XP2 RVA 0x25bd460
    PlayerConqueringAllyingMinors(PlayerQueries queries, EnvoyQueries& envoys)
        : EnvoyRequirement(std::move(queries), envoys) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnWarDeclared(View, View, Int);
    void OnPeaceDeclared(View, View);
    void OnPlayerGaveInfluenceToken(View, View, Int);

public:
    // XP2 declaration 0x23b8f60
    static const char * GetTypeName();
    // XP2 declaration 0x23b8f70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b9150
    // XP2 declaration 0x23b9200
    void Destruct();
};

class PlayerNotInvolvedMinors final : public EnvoyRequirement {
public:
    // Linux XP2 RVA 0x25ce840
    PlayerNotInvolvedMinors(PlayerQueries queries, EnvoyQueries& envoys)
        : EnvoyRequirement(std::move(queries), envoys) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnWarDeclared(View, View, Int);
    void OnPeaceDeclared(View, View);
    void OnPlayerGaveInfluenceToken(View, View, Int);

public:
    // XP2 declaration 0x23c19c0
    static const char * GetTypeName();
    // XP2 declaration 0x23c19d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c1bb0
    // XP2 declaration 0x23c1c60
    void Destruct();
};

} // namespace c6::requirements
