#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Relation.hpp"

namespace Simulation::Influence { struct EnvoyOrders; }
namespace GameCore::Player { struct Stats; }

namespace Simulation::Requirements {

struct EnvoyQueries {
    using Int = std::int32_t;
    RelationQueries& world;
    const Influence::EnvoyOrders& orders;
    std::function<const GameCore::Player::Stats*(Int)> statistics{};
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

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bd3c0
// Linux XP2 RVA 0x23bd420
class PlayerHasGivenInfluenceTokens final : public Simulation::Requirements::EnvoyRequirement {
public:
    // Linux XP2 RVA 0x25c49e0
    PlayerHasGivenInfluenceTokens(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::EnvoyQueries& envoys, Int minimum_q8 = 0)
        : Simulation::Requirements::EnvoyRequirement(std::move(queries), envoys), minimum_(minimum_q8 >> 8) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerGaveInfluenceToken(View, View);
private:
    Int minimum_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c0870
// Linux XP2 RVA 0x23c0940
class PlayerIsSuzerain final : public Simulation::Requirements::EnvoyRequirement {
public:
    // Linux XP2 RVA 0x25cc710
    PlayerIsSuzerain(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::EnvoyQueries& envoys)
        : Simulation::Requirements::EnvoyRequirement(std::move(queries), envoys) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerGaveInfluenceToken(View, View);
    void OnAllianceChanged(Int, Int);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23f3d20
// Linux XP2 RVA 0x23f3d80
class PlayerIsSuzerainBonusEnabled final : public Simulation::Requirements::EnvoyRequirement {
public:
    // Linux XP2 RVA 0x26334a0
    PlayerIsSuzerainBonusEnabled(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::EnvoyQueries& envoys)
        : Simulation::Requirements::EnvoyRequirement(std::move(queries), envoys) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerSuzerainUniqueBonusDisableChanged(const Simulation::Requirements::PlayerView*, bool);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c0c90
// Linux XP2 RVA 0x23c0d00
class PlayerIsSuzerainXType final : public Simulation::Requirements::EnvoyRequirement {
public:
    // Linux XP2 RVA 0x25ccf70
    PlayerIsSuzerainXType(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::EnvoyQueries& envoys, Int leader, Int amount_q8 = 0)
        : Simulation::Requirements::EnvoyRequirement(std::move(queries), envoys), leader_(leader), amount_(amount_q8 >> 8) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerGaveInfluenceToken(View, View);
private:
    Int leader_, amount_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

struct WarCountBounds {
    std::int32_t lower_q8 = 0, upper_q8 = 0;
    bool no_lower = false, no_upper = false;
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237c560
// Linux XP2 RVA 0x237c5c0
class PlayerCityStateProtector final : public Simulation::Requirements::EnvoyRequirement {
public:
    // Linux XP2 RVA 0x2517d20
    PlayerCityStateProtector(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::EnvoyQueries& envoys, Simulation::Requirements::WarCountBounds bounds = {})
        : Simulation::Requirements::EnvoyRequirement(std::move(queries), envoys), bounds_(bounds) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnTurnStarted(View);
private:
    Simulation::Requirements::WarCountBounds bounds_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b8d70
// Linux XP2 RVA 0x23b8dd0
class PlayerCompetingMinors final : public Simulation::Requirements::EnvoyRequirement {
public:
    // Linux XP2 RVA 0x25bcc40
    PlayerCompetingMinors(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::EnvoyQueries& envoys, Int percent_q8 = 0)
        : Simulation::Requirements::EnvoyRequirement(std::move(queries), envoys), percent_(percent_q8 >> 8) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerGaveInfluenceToken(View, View, Int);
private:
    Int percent_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c17d0
// Linux XP2 RVA 0x23c1830
class PlayerNotCompetingMinors final : public Simulation::Requirements::EnvoyRequirement {
public:
    // Linux XP2 RVA 0x25ce010
    PlayerNotCompetingMinors(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::EnvoyQueries& envoys)
        : Simulation::Requirements::EnvoyRequirement(std::move(queries), envoys) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerGaveInfluenceToken(View, View, Int);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b9150
// Linux XP2 RVA 0x23b9200
class PlayerConqueringAllyingMinors final : public Simulation::Requirements::EnvoyRequirement {
public:
    // Linux XP2 RVA 0x25bd460
    PlayerConqueringAllyingMinors(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::EnvoyQueries& envoys)
        : Simulation::Requirements::EnvoyRequirement(std::move(queries), envoys) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnWarDeclared(View, View, Int);
    void OnPeaceDeclared(View, View);
    void OnPlayerGaveInfluenceToken(View, View, Int);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c1bb0
// Linux XP2 RVA 0x23c1c60
class PlayerNotInvolvedMinors final : public Simulation::Requirements::EnvoyRequirement {
public:
    // Linux XP2 RVA 0x25ce840
    PlayerNotInvolvedMinors(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::EnvoyQueries& envoys)
        : Simulation::Requirements::EnvoyRequirement(std::move(queries), envoys) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnWarDeclared(View, View, Int);
    void OnPeaceDeclared(View, View);
    void OnPlayerGaveInfluenceToken(View, View, Int);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
