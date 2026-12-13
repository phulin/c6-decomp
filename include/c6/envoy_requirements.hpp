#pragma once

#include "c6/relation_requirements.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasGivenInfluenceTokens
public:
    // XP2 declaration 0x23bd3c0
    // XP2 declaration 0x23bd420
    virtual ~PlayerHasGivenInfluenceTokens();  // virtual slot 0
    // XP2 declaration 0x23bd270
    static const char * GetTypeName();
    // XP2 declaration 0x23bd280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSuzerain
public:
    // XP2 declaration 0x23c0870
    // XP2 declaration 0x23c0940
    virtual ~PlayerIsSuzerain();  // virtual slot 0
    // XP2 declaration 0x23c0610
    static const char * GetTypeName();
    // XP2 declaration 0x23c0620
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerIsSuzerainBonusEnabled final : public EnvoyRequirement {
public:
    // Linux XP2 RVA 0x26334a0
    PlayerIsSuzerainBonusEnabled(PlayerQueries queries, EnvoyQueries& envoys)
        : EnvoyRequirement(std::move(queries), envoys) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerSuzerainUniqueBonusDisableChanged(const PlayerView*, bool);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSuzerainBonusEnabled
public:
    // XP2 declaration 0x23f3d20
    // XP2 declaration 0x23f3d80
    virtual ~PlayerIsSuzerainBonusEnabled();  // virtual slot 0
    // XP2 declaration 0x23f3c50
    static const char * GetTypeName();
    // XP2 declaration 0x23f3c60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSuzerainXType
public:
    // XP2 declaration 0x23c0c90
    // XP2 declaration 0x23c0d00
    virtual ~PlayerIsSuzerainXType();  // virtual slot 0
    // XP2 declaration 0x23c0b00
    static const char * GetTypeName();
    // XP2 declaration 0x23c0b10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerCityStateProtector
public:
    // XP2 declaration 0x237c560
    // XP2 declaration 0x237c5c0
    virtual ~PlayerCityStateProtector();  // virtual slot 0
    // XP2 declaration 0x237c360
    static const char * GetTypeName();
    // XP2 declaration 0x237c370
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerCompetingMinors
public:
    // XP2 declaration 0x23b8d70
    // XP2 declaration 0x23b8dd0
    virtual ~PlayerCompetingMinors();  // virtual slot 0
    // XP2 declaration 0x23b8c20
    static const char * GetTypeName();
    // XP2 declaration 0x23b8c30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerNotCompetingMinors final : public EnvoyRequirement {
public:
    // Linux XP2 RVA 0x25ce010
    PlayerNotCompetingMinors(PlayerQueries queries, EnvoyQueries& envoys)
        : EnvoyRequirement(std::move(queries), envoys) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerGaveInfluenceToken(View, View, Int);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerNotCompetingMinors
public:
    // XP2 declaration 0x23c17d0
    // XP2 declaration 0x23c1830
    virtual ~PlayerNotCompetingMinors();  // virtual slot 0
    // XP2 declaration 0x23c1700
    static const char * GetTypeName();
    // XP2 declaration 0x23c1710
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerConqueringAllyingMinors
public:
    // XP2 declaration 0x23b9150
    // XP2 declaration 0x23b9200
    virtual ~PlayerConqueringAllyingMinors();  // virtual slot 0
    // XP2 declaration 0x23b8f60
    static const char * GetTypeName();
    // XP2 declaration 0x23b8f70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerNotInvolvedMinors
public:
    // XP2 declaration 0x23c1bb0
    // XP2 declaration 0x23c1c60
    virtual ~PlayerNotInvolvedMinors();  // virtual slot 0
    // XP2 declaration 0x23c19c0
    static const char * GetTypeName();
    // XP2 declaration 0x23c19d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::requirements
