#pragma once

#include "c6/geometry.hpp"
#include "c6/modifiers.hpp"

namespace c6 { struct NotificationTarget; struct WorkerCityID; }
namespace c6::initialization { struct StartingUnit; struct Player; }
namespace c6::diplomacy { struct DiplomaticRelations; enum class RelationSignal; }
namespace c6::requirements { struct CitySignals; }
namespace c6::great_people { struct GreatActivation; }
namespace c6::modifiers::collections { struct AllianceReference; struct Roster; }
namespace c6::modifiers::events { struct Objects; }

namespace c6::modifiers {

class ObjectPool {
public:
    using Weak = std::weak_ptr<ModifierObject>;
    using Entries = std::vector<std::pair<Id, Weak>>;

    ObjectPool();
    Id GetNextInstanceId() const;
    void SetNextInstanceId(Id);
    void Trim();
    void ClearObjects();
    Object Share(Object);
    void Append(Object);
    Object FindObject(Id) const;
    const Entries& GetObjects() const;
private:
    struct Index {
        Id next;
        std::map<ObjectTypeId, std::vector<Weak>> types{};
        Entries entries{};
    };
    Index live_, temporary_;

#if 0 // XP2 scaffold
// GameEffects::ObjectPool
public:
    // XP2 declaration 0x2335090
    ~ObjectPool();
    // No separate body
    ObjectPool(const GameEffects::ObjectPool &);
    // No separate body
    ObjectPool(GameEffects::ObjectPool &&);
    // No separate body
    GameEffects::ObjectPool & operator=(const GameEffects::ObjectPool &);
    // No separate body
    GameEffects::ObjectPool & operator=(GameEffects::ObjectPool &&);
#endif // XP2 scaffold
};

struct AllianceEffects {
    ModifierSystem& system;
    const diplomacy::DiplomaticRelations& relations;
    std::function<Object(const collections::AllianceReference&)> make_object;
    struct Row { Id type, minimum_level; std::string modifier; };
    std::vector<Row> rows{};
};

struct EventRules {
    events::Objects& objects;
    ModifierSystem& system;
    using Names = std::vector<std::string>;
    Names game{};
    std::function<Object(Id subtype, Id value)> game_object{};
    using Hash = std::uint32_t;
    // TraitModifiers rows after the left joins to LeaderTraits and CivilizationTraits.
    struct TraitRow { std::optional<Hash> leader, civilization; std::string modifier; };
    std::vector<TraitRow> traits{};
    std::map<Hash, Hash> inherit_from{};
    std::optional<Hash> barbarian_leader{};
    enum class Target { player, district, wonder, unit, military, city };
    std::map<std::pair<Id, Target>, Names> actions{};
};

class GameEventHandler {
public:
    using Unit = initialization::StartingUnit;
    using Movement = requirements::Signal<const Unit&, PlotCoord, PlotCoord>;
    GameEventHandler() = default;
    GameEventHandler(const GameEventHandler&) = delete;
    ~GameEventHandler();
    void Listen(Unsubscribe);
    void BindMovement(Movement&);
    void OnRelationSignal(AllianceEffects&, diplomacy::RelationSignal, Id first, Id second, Id value);
    void OnAllianceStarted_AttachGameEffects(AllianceEffects&, const collections::AllianceReference&);
    void OnAllianceEnded_DetachGameEffects(AllianceEffects&, const collections::AllianceReference&);
    void OnAllianceLeveled_ReapplyGameEffects(AllianceEffects&, Id first, Id second, Id new_level);
    void BindPlayerInitialization(EventRules&, collections::Roster&);
    void OnPlayerInitialized_AttachGameEffects(EventRules&, const initialization::Player*);
    void OnGameStarted_AttachGameEffects(EventRules&);
    void BindAnnexation(EventRules&, requirements::CitySignals&);
    void OnPlotAnnexed_ReapplyGameEffects(EventRules&, const Map::Plot&, WorkerCityID old_city);
    void BindActivation(EventRules&, const great_people::GreatActivation&);
    void OnGreatPersonActivated_AttachGameEffects(EventRules&, const great_people::GreatActivation&,
                                                 const Unit*, Id person);
    Unsubscribe WhenUnitMoves(NotificationTarget, Movement::Callback);
    Unsubscribe WhenPlayerUnitMoves(Id owner, Movement::Callback);

private:
    std::vector<Unsubscribe> handles_;
    std::map<std::uint64_t, Movement> unit_events_;
    std::map<Id, Movement> player_events_;

#if 0 // XP2 scaffold
// GameEffects::GameEventHandler
public:
    // XP2 declaration 0x23de2b0  stock wiring
    GameEventHandler(GameEffects::Instance & gameEffects);
    // No separate body
    GameEventHandler(const GameEffects::GameEventHandler &);
    // No separate body
    GameEventHandler(GameEffects::GameEventHandler &&);
    // XP2 declaration 0x23e7cf0
    ~GameEventHandler();
    // No separate body
    GameEffects::GameEventHandler & operator=(const GameEffects::GameEventHandler &);
    // No separate body
    GameEffects::GameEventHandler & operator=(GameEffects::GameEventHandler &&);
protected:
    // XP2 declaration 0x23e2db0  stock conditional
    void OnPlayerAgendaAdded_AttachGameEffects(const GameEffects::PlayerReference & player, GameCore::AgendaTypes agenda, GameCore::DiplomaticVisibilityTypes visibility);
    // XP2 declaration 0x23e6ff0
    void OnPrideMomentComplimented_AttachGameEffects(int momentID, GameCore::MomentTypes momentType, GameCore::PlayerTypes player, GameCore::PlayerTypes recipient);
    // XP2 declaration 0x23e77a0
    void OnGreatWorkAdded_AttachGameEffects(GameCore::City::Instance * pkCity, GameCore::GreatWorkTypes eGreatWork);
    // XP2 declaration 0x23e7a70
    void OnGreatWorkRemoved_DetachGameEffects(GameCore::City::Instance * pkCity, GameCore::GreatWorkTypes eGreatWork);
#endif // XP2 scaffold
};

} // namespace c6::modifiers
