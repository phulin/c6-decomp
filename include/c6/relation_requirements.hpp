#pragma once

#include "c6/player_requirements.hpp"

#include <set>
#include <span>

namespace c6 { struct PlotCoord; }
namespace c6::congress { struct Emergency; struct EmergencyStore; }
namespace c6::deals { struct Instance; }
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
    Signal<Int, const PlotCoord&, const PlotCoord&, Int, Int, Int> culture_bombed{};
    Signal<const PlayerView&, const PlayerView&, Int, bool> war{};
    Signal<const PlayerView*> started{};
    Alliance allied{}, ended{}, leveled{};
    Signal<Int, Int, const deals::Instance&> deal_enacted{};
    std::function<void(Int observer, Int player, std::uint32_t promise, Int turn)> add_incursion{};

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

class CultureBombed final : public RelationRequirement {
public:
    // Linux XP2 RVA 0x25088a0
    CultureBombed(PlayerQueries queries, RelationQueries& relations)
        : RelationRequirement(std::move(queries), relations) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCultureBombed(Int owner, Int previous);

#if 0 // XP2 scaffold
// GameEffects::Requirements::CultureBombed
public:
    // XP2 declaration 0x2378240
    // XP2 declaration 0x23782a0
    virtual ~CultureBombed();  // virtual slot 0
    // XP2 declaration 0x2378170
    static const char * GetTypeName();
    // XP2 declaration 0x2378180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerHasMet final : public RelationRequirement {
public:
    // Linux XP2 RVA 0x25265a0
    PlayerHasMet(PlayerQueries queries, RelationQueries& relations)
        : RelationRequirement(std::move(queries), relations) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayersMet(View, View);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasMet
public:
    // XP2 declaration 0x2383650
    // XP2 declaration 0x23836b0
    virtual ~PlayerHasMet();  // virtual slot 0
    // XP2 declaration 0x2383580
    static const char * GetTypeName();
    // XP2 declaration 0x2383590
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerMetXTurnsAgo final : public RelationRequirement {
public:
    // Linux XP2 RVA 0x2533f40
    PlayerMetXTurnsAgo(PlayerQueries queries, RelationQueries& world, Int turns_q8 = 10 * 256)
        : RelationRequirement(std::move(queries), world), turns_(turns_q8 >> 8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayersMet(View, View);
    void OnPlayerTurnStarted(const PlayerView*);
private:
    Int turns_;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerMetXTurnsAgo
public:
    // XP2 declaration 0x2387c60
    // XP2 declaration 0x2387ce0
    virtual ~PlayerMetXTurnsAgo();  // virtual slot 0
    // XP2 declaration 0x2387a70
    static const char * GetTypeName();
    // XP2 declaration 0x2387a80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerAtWarAndHaveMet final : public RelationRequirement {
public:
    // Linux XP2 RVA 0x25b9b00
    PlayerAtWarAndHaveMet(PlayerQueries queries, RelationQueries& relations)
        : RelationRequirement(std::move(queries), relations) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerMet(View, View);
    void OnWarDeclared(View, View, Int);
    void OnPeaceDeclared(View, View);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAtWarAndHaveMet
public:
    // XP2 declaration 0x23b7590
    // XP2 declaration 0x23b7640
    virtual ~PlayerAtWarAndHaveMet();  // virtual slot 0
    // XP2 declaration 0x23b7390
    static const char * GetTypeName();
    // XP2 declaration 0x23b73a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerIsAtPeace final : public RelationRequirement {
public:
    // Linux XP2 RVA 0x25c7cf0
    PlayerIsAtPeace(PlayerQueries queries, RelationQueries& world, Int minimum_q8 = -256)
        : RelationRequirement(std::move(queries), world), minimum_(minimum_q8 >> 8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnWarDeclared(View, View, Int);
    void OnPeaceDeclared(View, View);
    void OnTurnStarted(const PlayerView*);
private:
    Int minimum_;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsAtPeace
public:
    // XP2 declaration 0x23be940
    // XP2 declaration 0x23bea10
    virtual ~PlayerIsAtPeace();  // virtual slot 0
    // XP2 declaration 0x23be650
    static const char * GetTypeName();
    // XP2 declaration 0x23be660
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerIsAtPeaceWithAllMajors final : public RelationRequirement {
public:
    // Linux XP2 RVA 0x25c8560
    PlayerIsAtPeaceWithAllMajors(PlayerQueries queries, RelationQueries& relations)
        : RelationRequirement(std::move(queries), relations) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnWarDeclared(View, View, Int);
    void OnPeaceDeclared(View, View);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors
public:
    // XP2 declaration 0x23bee00
    // XP2 declaration 0x23beeb0
    virtual ~PlayerIsAtPeaceWithAllMajors();  // virtual slot 0
    // XP2 declaration 0x23bec40
    static const char * GetTypeName();
    // XP2 declaration 0x23bec50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerIsAtWar final : public RelationRequirement {
public:
    // Linux XP2 RVA 0x25c8db0
    PlayerIsAtWar(PlayerQueries queries, RelationQueries& relations)
        : RelationRequirement(std::move(queries), relations) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnWar(View, View);
private:
    Int owner_ = -1;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsAtWar
public:
    // XP2 declaration 0x23bf1a0
    // XP2 declaration 0x23bf220
    virtual ~PlayerIsAtWar();  // virtual slot 0
    // XP2 declaration 0x23bf000
    static const char * GetTypeName();
    // XP2 declaration 0x23bf010
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerHasActiveAllianceOfAtLeastLevel final : public RelationRequirement {
public:
    // Linux XP2 RVA 0x25c0ec0
    PlayerHasActiveAllianceOfAtLeastLevel(PlayerQueries queries, RelationQueries& world, Int level_q8 = 0)
        : RelationRequirement(std::move(queries), world), level_(level_q8 >> 8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnAllianceUpdated(Int, Int);
private:
    Int level_;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel
public:
    // XP2 declaration 0x23bbbb0
    // XP2 declaration 0x23bbc60
    virtual ~PlayerHasActiveAllianceOfAtLeastLevel();  // virtual slot 0
    // XP2 declaration 0x23bbc80
    static const char * GetTypeName();
    // XP2 declaration 0x23bbc90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerAllianceLevelWithPlayer final : public RelationRequirement {
public:
    // Linux XP2 RVA 0x25b86b0
    PlayerAllianceLevelWithPlayer(PlayerQueries queries, RelationQueries& world, Int level_q8 = 0)
        : RelationRequirement(std::move(queries), world), level_(level_q8 >> 8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnAllianceLevelIncreased(Int, Int, Int);
private:
    Int level_;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAllianceLevelWithPlayer
public:
    // XP2 declaration 0x23b6e60
    // XP2 declaration 0x23b6ec0
    virtual ~PlayerAllianceLevelWithPlayer();  // virtual slot 0
    // XP2 declaration 0x23b6ee0
    static const char * GetTypeName();
    // XP2 declaration 0x23b6ef0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerHasManyAlliances final : public RelationRequirement {
public:
    // Linux XP2 RVA 0x25c6cc0
    PlayerHasManyAlliances(PlayerQueries queries, RelationQueries& world,
                           Int min_owner_q8 = 256, bool fewer = false)
        : RelationRequirement(std::move(queries), world), minimum_(min_owner_q8 >> 8), fewer_(fewer) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTurnStarted(View);
private:
    Int minimum_;
    bool fewer_;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasManyAlliances
public:
    // XP2 declaration 0x23be290
    // XP2 declaration 0x23be2f0
    virtual ~PlayerHasManyAlliances();  // virtual slot 0
    // XP2 declaration 0x23be100
    static const char * GetTypeName();
    // XP2 declaration 0x23be110
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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
    // Linux XP2 RVA 0x252f510
    PlayerIsNeighbor(PlayerQueries queries, WarQueries& data)
        : RelationRequirement(std::move(queries), data.world), data_(data) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityChanged(const WorkerCityID&);
private:
    WarQueries& data_;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsNeighbor
public:
    // XP2 declaration 0x2386530
    // XP2 declaration 0x23865b0
    virtual ~PlayerIsNeighbor();  // virtual slot 0
    // XP2 declaration 0x2386520
    static const char * GetTypeName();
    // XP2 declaration 0x23865d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerAtWarWithNeighbor final : public RelationRequirement {
public:
    // Linux XP2 RVA 0x25bab70
    PlayerAtWarWithNeighbor(PlayerQueries queries, WarQueries& data)
        : RelationRequirement(std::move(queries), data.world), data_(data) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnWarStateChanged(View, View);
private:
    WarQueries& data_;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAtWarWithNeighbor
public:
    // XP2 declaration 0x23b7ce0
    // XP2 declaration 0x23b7d60
    virtual ~PlayerAtWarWithNeighbor();  // virtual slot 0
    // XP2 declaration 0x23b7b80
    static const char * GetTypeName();
    // XP2 declaration 0x23b7b90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct DeclarationOptions {
    bool while_met = false;
    bool exclude_emergencies = false;
    std::string war_type{};
};

class PlayerDeclaredWar final : public RelationRequirement {
public:
    // Linux XP2 RVA 0x25bdcc0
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerDeclaredWar
public:
    // XP2 declaration 0x23b9730
    // XP2 declaration 0x23b97b0
    virtual ~PlayerDeclaredWar();  // virtual slot 0
    // XP2 declaration 0x23b9420
    static const char * GetTypeName();
    // XP2 declaration 0x23b9430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerDealEnacted final : public RelationRequirement {
public:
    // Linux XP2 RVA 0x2519570
    PlayerDealEnacted(PlayerQueries queries, RelationQueries& relations)
        : RelationRequirement(std::move(queries), relations) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnDealEnacted(Int, Int, const deals::Instance&);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerDealEnacted
public:
    // XP2 declaration 0x237d1a0
    // XP2 declaration 0x237d200
    virtual ~PlayerDealEnacted();  // virtual slot 0
    // XP2 declaration 0x237d0e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerTurnStarted final : public RelationRequirement {
public:
    // Linux XP2 RVA 0x2537a10
    PlayerTurnStarted(PlayerQueries queries, RelationQueries& relations)
        : RelationRequirement(std::move(queries), relations) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView*);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerTurnStarted
public:
    // XP2 declaration 0x2389370
    // XP2 declaration 0x23893d0
    virtual ~PlayerTurnStarted();  // virtual slot 0
    // XP2 declaration 0x23892b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerWithShieldOrOnIt final : public RelationRequirement {
public:
    // Linux XP2 RVA 0x2538a20
    PlayerWithShieldOrOnIt(PlayerQueries queries, RelationQueries& relations, Int agreement_value_q8 = 0)
        : RelationRequirement(std::move(queries), relations), minimum_(agreement_value_q8 >> 8) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnDealEnacted(Int, Int, const deals::Instance&);
    void OnPlayerTurnStart(const PlayerView*);
private:
    Int minimum_;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerWithShieldOrOnIt
public:
    // XP2 declaration 0x23897a0
    // XP2 declaration 0x2389820
    virtual ~PlayerWithShieldOrOnIt();  // virtual slot 0
    // XP2 declaration 0x23895d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::requirements
