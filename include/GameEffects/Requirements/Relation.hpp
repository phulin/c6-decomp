#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Map/IInstance.hpp"
#include "GameEffects/Requirements/Player.hpp"

#include <set>
#include <span>

namespace GameCore::Emergency { struct Instance; }
namespace Simulation::Congress { struct EmergencyStore; }
namespace GameCore::Diplomacy::Deal { struct Instance; }
namespace GameCore::Game { struct DiplomaticRelations; }
namespace GameCore::Player { struct Diplomacy; }
namespace Simulation::Diplomacy { struct WarContext; }

namespace Simulation::Initialization { struct Initializer; }

namespace Simulation::Requirements {

Initialization::Initializer* RelationGame(const Object&);
const GameEffects::IPlayerInterface* RelationPlayerInterface(const Object&);
const GameCore::Player::Instance* RelationPlayer(const Object&);
GameEffects::PlayerReference SignalPlayer(Initialization::Initializer*, int);

struct RelationQueries {
    using Int = std::int32_t;
    using Pair = Signal<const PlayerView&, const PlayerView&>;
    using Alliance = Signal<const PlayerView&, const PlayerView&, Int>;

    const GameCore::Game::DiplomaticRelations& relations;
    const Int& turn;
    std::span<const Int> majors;
    std::function<bool(Int)> alive;
    std::function<const GameCore::Emergency::Instance*(const Object&)> emergency{};
    // The HAS_MET_AND_BEEN_TO_WAR blackboard cell belongs to the context player.
    std::set<std::pair<Int, Int>> met_at_war{};
    Pair met{}, peace{};
    Signal<Int, const PlotCoord&, const PlotCoord&, Int, Int, Int> culture_bombed{};
    Signal<const PlayerView&, const PlayerView&, Int, bool> war{};
    Signal<const PlayerView*> started{};
    Alliance allied{}, ended{}, leveled{};
    Signal<Int, Int, const GameCore::Diplomacy::Deal::Instance&> deal_enacted{};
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

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2378240
// Linux XP2 RVA 0x23782a0
class CultureBombed final : public Simulation::Requirements::RelationRequirement {
public:
    // Linux XP2 RVA 0x25088a0
    CultureBombed(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& relations)
        : Simulation::Requirements::RelationRequirement(std::move(queries), relations) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCultureBombed(Int owner, Int previous);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2383650
// Linux XP2 RVA 0x23836b0
class PlayerHasMet final : public Simulation::Requirements::RelationRequirement {
public:
    // Linux XP2 RVA 0x25265a0
    PlayerHasMet(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& relations)
        : Simulation::Requirements::RelationRequirement(std::move(queries), relations) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayersMet(View, View);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2387c60
// Linux XP2 RVA 0x2387ce0
class PlayerMetXTurnsAgo final : public Simulation::Requirements::RelationRequirement {
public:
    // Linux XP2 RVA 0x2533f40
    PlayerMetXTurnsAgo(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& world, Int turns_q8 = 10 * 256)
        : Simulation::Requirements::RelationRequirement(std::move(queries), world), turns_(turns_q8 >> 8) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayersMet(View, View);
    void OnPlayerTurnStarted(const Simulation::Requirements::PlayerView*);
private:
    Int turns_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b7590
// Linux XP2 RVA 0x23b7640
class PlayerAtWarAndHaveMet final : public Simulation::Requirements::RelationRequirement {
public:
    // Linux XP2 RVA 0x25b9b00
    PlayerAtWarAndHaveMet(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& relations)
        : Simulation::Requirements::RelationRequirement(std::move(queries), relations) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerMet(View, View);
    void OnWarDeclared(View, View, Int);
    void OnPeaceDeclared(View, View);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

class PlayerIsAtPeace final : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x25c7cf0
    PlayerIsAtPeace() = default;
    ~PlayerIsAtPeace() override;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool OnInitialize(const RequirementParameters&) override;
    RequirementState Test() override;
    void OnWarDeclared(const PlayerReference&, const PlayerReference&, GameCore::WarTypes);
    void OnPeaceDeclared(const PlayerReference&, const PlayerReference&);
    void OnTurnStarted(const PlayerReference&);
private:
    int m_minNumberTurns = -1;
    GameCore::Message::Handle m_OnWarDeclaredHandle;
    GameCore::Message::Handle m_OnPeaceDeclaredHandle;
    GameCore::Message::Handle m_OnPlayerMetHandle;
    GameCore::Message::Handle m_OnPlayerTurnStartedHandle;
};

// Linux XP2 RVA 0x23bee00
// Linux XP2 RVA 0x23beeb0
class PlayerIsAtPeaceWithAllMajors final : public Simulation::Requirements::RelationRequirement {
public:
    // Linux XP2 RVA 0x25c8560
    PlayerIsAtPeaceWithAllMajors(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& relations)
        : Simulation::Requirements::RelationRequirement(std::move(queries), relations) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnWarDeclared(View, View, Int);
    void OnPeaceDeclared(View, View);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23bf1a0
// Linux XP2 RVA 0x23bf220
class PlayerIsAtWar final : public Simulation::Requirements::RelationRequirement {
public:
    // Linux XP2 RVA 0x25c8db0
    PlayerIsAtWar(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& relations)
        : Simulation::Requirements::RelationRequirement(std::move(queries), relations) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnWar(View, View);
private:
    Int owner_ = -1;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23bbbb0
// Linux XP2 RVA 0x23bbc60
class PlayerHasActiveAllianceOfAtLeastLevel final : public Simulation::Requirements::RelationRequirement {
public:
    // Linux XP2 RVA 0x25c0ec0
    PlayerHasActiveAllianceOfAtLeastLevel(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& world, Int level_q8 = 0)
        : Simulation::Requirements::RelationRequirement(std::move(queries), world), level_(level_q8 >> 8) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnAllianceUpdated(Int, Int);
private:
    Int level_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b6e60
// Linux XP2 RVA 0x23b6ec0
class PlayerAllianceLevelWithPlayer final : public Simulation::Requirements::RelationRequirement {
public:
    // Linux XP2 RVA 0x25b86b0
    PlayerAllianceLevelWithPlayer(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& world, Int level_q8 = 0)
        : Simulation::Requirements::RelationRequirement(std::move(queries), world), level_(level_q8 >> 8) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnAllianceLevelIncreased(Int, Int, Int);
private:
    Int level_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23be290
// Linux XP2 RVA 0x23be2f0
class PlayerHasManyAlliances final : public Simulation::Requirements::RelationRequirement {
public:
    // Linux XP2 RVA 0x25c6cc0
    PlayerHasManyAlliances(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& world,
                           Int min_owner_q8 = 256, bool fewer = false)
        : Simulation::Requirements::RelationRequirement(std::move(queries), world), minimum_(min_owner_q8 >> 8), fewer_(fewer) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnTurnStarted(View);
private:
    Int minimum_;
    bool fewer_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

struct WarQueries {
    using Int = std::int32_t;
    RelationQueries& world;
    const Diplomacy::WarContext& wars;
    const Congress::EmergencyStore& emergencies;
    [[nodiscard]] Int IsFightingJointWarAgainst(Int actor, Int target) const;
    [[nodiscard]] bool IsFightingAnyJointWarWith(Int actor, Int other) const;
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2386530
// Linux XP2 RVA 0x23865b0
class PlayerIsNeighbor final : public Simulation::Requirements::RelationRequirement {
public:
    // Linux XP2 RVA 0x252f510
    PlayerIsNeighbor(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::WarQueries& data)
        : Simulation::Requirements::RelationRequirement(std::move(queries), data.world), data_(data) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityChanged(const Simulation::WorkerCityID&);
private:
    Simulation::Requirements::WarQueries& data_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b7ce0
// Linux XP2 RVA 0x23b7d60
class PlayerAtWarWithNeighbor final : public Simulation::Requirements::RelationRequirement {
public:
    // Linux XP2 RVA 0x25bab70
    PlayerAtWarWithNeighbor(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::WarQueries& data)
        : Simulation::Requirements::RelationRequirement(std::move(queries), data.world), data_(data) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnWarStateChanged(View, View);
private:
    Simulation::Requirements::WarQueries& data_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

struct DeclarationOptions {
    bool while_met = false;
    bool exclude_emergencies = false;
    std::string war_type{};
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b9730
// Linux XP2 RVA 0x23b97b0
class PlayerDeclaredWar final : public Simulation::Requirements::RelationRequirement {
public:
    // Linux XP2 RVA 0x25bdcc0
    PlayerDeclaredWar(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::WarQueries& data, Simulation::Requirements::DeclarationOptions options = {})
        : Simulation::Requirements::RelationRequirement(std::move(queries), data.world), data_(data), options_(std::move(options)) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnWarDeclared(View, View, Int);
    void OnPeaceDeclared(View, View);
private:
    Simulation::Requirements::WarQueries& data_;
    Simulation::Requirements::DeclarationOptions options_;
    Int opponent_ = -1, type_ = -1;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x237d1a0
// Linux XP2 RVA 0x237d200
class PlayerDealEnacted final : public Simulation::Requirements::RelationRequirement {
public:
    // Linux XP2 RVA 0x2519570
    PlayerDealEnacted(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& relations)
        : Simulation::Requirements::RelationRequirement(std::move(queries), relations) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnDealEnacted(Int, Int, const GameCore::Diplomacy::Deal::Instance&);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2389370
// Linux XP2 RVA 0x23893d0
class PlayerTurnStarted final : public Simulation::Requirements::RelationRequirement {
public:
    // Linux XP2 RVA 0x2537a10
    PlayerTurnStarted(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& relations)
        : Simulation::Requirements::RelationRequirement(std::move(queries), relations) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerTurnStart(const Simulation::Requirements::PlayerView*);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23897a0
// Linux XP2 RVA 0x2389820
class PlayerWithShieldOrOnIt final : public Simulation::Requirements::RelationRequirement {
public:
    // Linux XP2 RVA 0x2538a20
    PlayerWithShieldOrOnIt(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& relations, Int agreement_value_q8 = 0)
        : Simulation::Requirements::RelationRequirement(std::move(queries), relations), minimum_(agreement_value_q8 >> 8) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnDealEnacted(Int, Int, const GameCore::Diplomacy::Deal::Instance&);
    void OnPlayerTurnStart(const Simulation::Requirements::PlayerView*);
private:
    Int minimum_;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
