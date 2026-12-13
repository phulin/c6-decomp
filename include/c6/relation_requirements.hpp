#pragma once

#include "c6/player_requirements.hpp"

#include <set>
#include <span>

namespace c6::congress { struct Emergency; struct EmergencyStore; }
namespace c6::diplomacy { struct DiplomaticRelations; struct PlayerDiplomacy; struct WarContext; }

namespace c6::requirements {

struct RelationQueries {
    using Int = std::int32_t;
    using Pair = Signal<const PlayerView&, const PlayerView&>;
    using Alliance = Signal<const PlayerView&, const PlayerView&, Int>;

    const diplomacy::DiplomaticRelations& relations;
    const Int& turn;
    std::span<const Int> majors;
    std::function<bool(Int)> alive;
    std::function<const congress::Emergency*(const Object&)> emergency{};
    // The HAS_MET_AND_BEEN_TO_WAR blackboard cell belongs to the context player.
    std::set<std::pair<Int, Int>> met_at_war{};
    Pair met{}, peace{};
    Signal<const PlayerView&, const PlayerView&, Int, bool> war{};
    Signal<const PlayerView*> started{};
    Alliance allied{}, ended{}, leveled{};

    [[nodiscard]] bool IsAtWarWith(Int player, Int other) const;
    [[nodiscard]] bool IsAtWarWithAnyMajorCiv(Int player) const;
    [[nodiscard]] Int GetNumAlliances(Int player) const;
};

class RelationRequirement : public PlayerRequirement {
public:
    RelationRequirement(PlayerQueries queries, RelationQueries& relations)
        : PlayerRequirement(std::move(queries)), world_(relations) {}
protected:
    using Int = std::int32_t;
    using View = const PlayerView&;
    bool BothInPair(View, View) const;
    bool ContextInPair(View, View) const;
    bool SubjectInPair(View, View) const;
    RelationQueries& world_;
};

class PlayerHasMet final : public RelationRequirement {
public:
    using RelationRequirement::RelationRequirement;
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayersMet(View, View);
};

class PlayerMetXTurnsAgo final : public RelationRequirement {
public:
    PlayerMetXTurnsAgo(PlayerQueries queries, RelationQueries& world, Int turns_q8 = 10 * 256)
        : RelationRequirement(std::move(queries), world), turns_(turns_q8 >> 8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayersMet(View, View);
    void OnPlayerTurnStarted(const PlayerView*);
private:
    Int turns_;
};

class PlayerAtWarAndHaveMet final : public RelationRequirement {
public:
    using RelationRequirement::RelationRequirement;
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerMet(View, View);
    void OnWarDeclared(View, View, Int);
    void OnPeaceDeclared(View, View);
};

class PlayerIsAtPeace final : public RelationRequirement {
public:
    PlayerIsAtPeace(PlayerQueries queries, RelationQueries& world, Int minimum_q8 = -256)
        : RelationRequirement(std::move(queries), world), minimum_(minimum_q8 >> 8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnWarDeclared(View, View, Int);
    void OnPeaceDeclared(View, View);
    void OnTurnStarted(const PlayerView*);
private:
    Int minimum_;
};

class PlayerIsAtPeaceWithAllMajors final : public RelationRequirement {
public:
    using RelationRequirement::RelationRequirement;
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnWarDeclared(View, View, Int);
    void OnPeaceDeclared(View, View);
};

class PlayerIsAtWar final : public RelationRequirement {
public:
    using RelationRequirement::RelationRequirement;
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnWar(View, View);
private:
    Int owner_ = -1;
};

class PlayerHasActiveAllianceOfAtLeastLevel final : public RelationRequirement {
public:
    PlayerHasActiveAllianceOfAtLeastLevel(PlayerQueries queries, RelationQueries& world, Int level_q8 = 0)
        : RelationRequirement(std::move(queries), world), level_(level_q8 >> 8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnAllianceUpdated(Int, Int);
private:
    Int level_;
};

class PlayerAllianceLevelWithPlayer final : public RelationRequirement {
public:
    PlayerAllianceLevelWithPlayer(PlayerQueries queries, RelationQueries& world, Int level_q8 = 0)
        : RelationRequirement(std::move(queries), world), level_(level_q8 >> 8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnAllianceLevelIncreased(Int, Int, Int);
private:
    Int level_;
};

class PlayerHasManyAlliances final : public RelationRequirement {
public:
    PlayerHasManyAlliances(PlayerQueries queries, RelationQueries& world,
                           Int min_owner_q8 = 256, bool fewer = false)
        : RelationRequirement(std::move(queries), world), minimum_(min_owner_q8 >> 8), fewer_(fewer) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTurnStarted(View);
private:
    Int minimum_;
    bool fewer_;
};

struct WarQueries {
    using Int = std::int32_t;
    RelationQueries& world;
    const diplomacy::WarContext& wars;
    const congress::EmergencyStore& emergencies;
    [[nodiscard]] Int IsFightingJointWarAgainst(Int actor, Int target) const;
    [[nodiscard]] bool IsFightingAnyJointWarWith(Int actor, Int other) const;
};

class PlayerIsNeighbor final : public RelationRequirement {
public:
    PlayerIsNeighbor(PlayerQueries queries, WarQueries& data)
        : RelationRequirement(std::move(queries), data.world), data_(data) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityChanged(const WorkerCityID&);
private:
    WarQueries& data_;
};

class PlayerAtWarWithNeighbor final : public RelationRequirement {
public:
    PlayerAtWarWithNeighbor(PlayerQueries queries, WarQueries& data)
        : RelationRequirement(std::move(queries), data.world), data_(data) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnWarStateChanged(View, View);
private:
    WarQueries& data_;
};

struct DeclarationOptions {
    bool while_met = false;
    bool exclude_emergencies = false;
    std::string war_type{};
};

class PlayerDeclaredWar final : public RelationRequirement {
public:
    PlayerDeclaredWar(PlayerQueries queries, WarQueries& data, DeclarationOptions options = {})
        : RelationRequirement(std::move(queries), data.world), data_(data), options_(std::move(options)) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnWarDeclared(View, View, Int);
    void OnPeaceDeclared(View, View);
private:
    WarQueries& data_;
    DeclarationOptions options_;
    Int opponent_ = -1, type_ = -1;
};

} // namespace c6::requirements
