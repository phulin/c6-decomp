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
    RelationRequirement(PlayerQueries queries, RelationQueries& relations);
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
    CultureBombed(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& relations);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCultureBombed(Int owner, Int previous);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

class PlayerHasMet final : public SimpleRequirement {
public:
    PlayerHasMet();
    ~PlayerHasMet() override;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool OnInitialize(const RequirementParameters&) override;
    RequirementState Test() override;
    void OnPlayersMet(PlayerReference a, PlayerReference b);
private:
    GameCore::Message::Handle m_OnHasMetEventHandle;
};

// Linux XP2 RVA 0x2387c60
// Linux XP2 RVA 0x2387ce0
class PlayerMetXTurnsAgo final : public Simulation::Requirements::RelationRequirement {
public:
    PlayerMetXTurnsAgo(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& world, Int turns_q8 = 10 * 256);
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
    PlayerAtWarAndHaveMet(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& relations);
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

class PlayerIsAtPeaceWithAllMajors final : public SimpleRequirement {
public:
    PlayerIsAtPeaceWithAllMajors();
    ~PlayerIsAtPeaceWithAllMajors() override;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool OnInitialize(const RequirementParameters&) override;
    RequirementState Test() override;
    void OnWarDeclared(const PlayerReference& a, const PlayerReference& b, GameCore::WarTypes);
    void OnPeaceDeclared(const PlayerReference& a, const PlayerReference& b);
private:
    GameCore::Message::Handle m_OnWarDeclaredHandle;
    GameCore::Message::Handle m_OnPeaceDeclaredHandle;
    GameCore::Message::Handle m_OnPlayerMetHandle;
};

class PlayerIsAtWar final : public SimpleRequirement {
public:
    PlayerIsAtWar();
    ~PlayerIsAtWar() override;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool OnInitialize(const RequirementParameters&) override;
    RequirementState Test() override;
    void OnWar(const PlayerReference& a, const PlayerReference& b);
private:
    GameCore::Message::Handle m_OnWarDeclaredHandle;
    GameCore::Message::Handle m_OnPeaceDeclaredHandle;
    GameCore::PlayerTypes m_Player = GameCore::PlayerTypes(-1);
};

// Linux XP2 RVA 0x23bbbb0
// Linux XP2 RVA 0x23bbc60
class PlayerHasActiveAllianceOfAtLeastLevel final : public Simulation::Requirements::RelationRequirement {
public:
    PlayerHasActiveAllianceOfAtLeastLevel(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& world, Int level_q8 = 0);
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
    PlayerAllianceLevelWithPlayer(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& world, Int level_q8 = 0);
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
    PlayerHasManyAlliances(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& world,
                           Int min_owner_q8 = 256, bool fewer = false);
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
    [[nodiscard]] static bool IsFightingAnyJointWarWith(const GameCore::Game::DiplomaticRelations&, Int actor, Int other);
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2386530
// Linux XP2 RVA 0x23865b0
class PlayerIsNeighbor final : public Simulation::Requirements::RelationRequirement {
public:
    PlayerIsNeighbor(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::WarQueries& data);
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
    PlayerAtWarWithNeighbor(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::WarQueries& data);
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

namespace GameEffects::Requirements {

class PlayerDeclaredWar final : public SimpleRequirement {
public:
    PlayerDeclaredWar();
    ~PlayerDeclaredWar() override;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool OnInitialize(const RequirementParameters&) override;
    RequirementState Test() override;
    void OnWarDeclared(const PlayerReference& a, const PlayerReference& b, GameCore::WarTypes warType);
    void OnPeaceDeclared(const PlayerReference& a, const PlayerReference& b);
private:
    GameCore::Message::Handle m_OnWarDeclaredHandle;
    GameCore::Message::Handle m_OnPeaceDeclaredHandle;
    GameCore::PlayerTypes m_localPlayerWatch = GameCore::PlayerTypes(-1);
    GameCore::WarTypes m_neededWarType = GameCore::WarTypes(-1);
    bool m_mustHaveMet = false;
    bool m_excludeJointEmergencies = false;
};

// Linux XP2 RVA 0x237d1a0
// Linux XP2 RVA 0x237d200
class PlayerDealEnacted final : public Simulation::Requirements::RelationRequirement {
public:
    PlayerDealEnacted(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& relations);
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
    PlayerTurnStarted(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& relations);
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
    PlayerWithShieldOrOnIt(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& relations, Int agreement_value_q8 = 0);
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
