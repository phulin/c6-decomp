#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Map/IInstance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"

namespace GameCore::Player { struct ComponentID; }
namespace Simulation { struct WorkerCityID; }
namespace GameCore::City { struct Instance; }
namespace GameCore::Unit { struct Instance; }
namespace GameCore::Player { struct Instance; }
namespace GameCore::Game { struct DiplomaticRelations; }
namespace Simulation::Diplomacy { enum class RelationSignal; }
namespace Simulation::Requirements { struct CitySignals; }
namespace Simulation::GreatPeople { struct GreatActivation; }
namespace Simulation::Modifiers::Collections { struct AllianceReference; struct Roster; }
namespace Simulation::Modifiers::Events { struct Objects; }

namespace GameEffects {

class ObjectPool {
public:
    using Weak = std::weak_ptr<GameEffects::Objects::ModifierObject>;
    using Entries = std::vector<std::pair<Simulation::Modifiers::Id, Weak>>;

    ObjectPool();
    Simulation::Modifiers::Id GetNextInstanceId() const;
    void SetNextInstanceId(Simulation::Modifiers::Id);
    void Trim();
    void ClearObjects();
    Simulation::Modifiers::Object Share(Simulation::Modifiers::Object);
    void Append(Simulation::Modifiers::Object);
    Simulation::Modifiers::Object FindObject(Simulation::Modifiers::Id) const;
    const Entries& GetObjects() const;
private:
    struct Index {
        Simulation::Modifiers::Id next;
        std::map<Simulation::Modifiers::ObjectTypeId, std::vector<Weak>> types{};
        Entries entries{};
    };
    Index live_, temporary_;

public:
    // XP2 declaration 0x2335090
    void Destruct();
};

} // namespace GameEffects

namespace Simulation::Modifiers {

struct AllianceEffects {
    GameEffects::ModifierSystem& system;
    GameCore::Game::DiplomaticRelations& relations;
    Events::Objects& objects;
    struct Row { Id type, minimum_level; std::string modifier; };
    std::vector<Row> rows{};
};

struct EventRules {
    Events::Objects& objects;
    GameEffects::ModifierSystem& system;
    using Names = std::vector<std::string>;
    Names game{};
    using Hash = std::uint32_t;
    // TraitModifiers rows after the left joins to LeaderTraits and CivilizationTraits.
    struct TraitRow { std::optional<Hash> leader, civilization; std::string modifier; };
    std::vector<TraitRow> traits{};
    std::map<Hash, Hash> inherit_from{};
    std::optional<Hash> barbarian_leader{};
    std::map<Id, std::string> agenda_types{};
    std::map<std::string, Names> agenda_traits{};
    std::map<Hash, std::string> moment_commemorations{};
    std::map<std::string, Names> compliments{};
    struct GreatWork { Hash hash; Names modifiers; };
    std::map<Id, GreatWork> great_works{};
    enum class Target { player, district, wonder, unit, military, city };
    std::map<std::pair<Id, Target>, Names> actions{};
};

class GameEventHandler {
public:
    using Unit = GameCore::Unit::Instance;
    using Movement = Requirements::Signal<const Unit&, PlotCoord, PlotCoord>;
    GameEventHandler() = default;
    GameEventHandler(const GameEventHandler&) = delete;
    ~GameEventHandler();
    void Listen(Unsubscribe);
    void BindMovement(Movement&);
    void OnRelationSignal(AllianceEffects&, Diplomacy::RelationSignal, Id first, Id second, Id value);
    void OnAllianceStarted_AttachGameEffects(AllianceEffects&, const Collections::AllianceReference&);
    void OnAllianceEnded_DetachGameEffects(AllianceEffects&, const Collections::AllianceReference&);
    void OnAllianceLeveled_ReapplyGameEffects(AllianceEffects&, Id first, Id second, Id new_level);
    void BindPlayerInitialization(EventRules&, Collections::Roster&);
    void OnPlayerInitialized_AttachGameEffects(EventRules&, const GameCore::Player::Instance*);
    void OnPlayerAgendaAdded_AttachGameEffects(EventRules&, const GameCore::Player::Instance*, Id agenda, Id visibility);
    void OnPrideMomentComplimented_AttachGameEffects(EventRules&, Id moment, Id type, Id player, Id recipient);
    void OnGreatWorkAdded_AttachGameEffects(EventRules&, const GameCore::City::Instance*, Id work);
    void OnGreatWorkRemoved_DetachGameEffects(EventRules&, const GameCore::City::Instance*, Id work);
    void OnGameStarted_AttachGameEffects(EventRules&);
    void BindAnnexation(EventRules&, Requirements::CitySignals&);
    void OnPlotAnnexed_ReapplyGameEffects(EventRules&, const GameCore::Map::IInstance::Plot&, WorkerCityID old_city);
    void BindActivation(EventRules&, const GreatPeople::GreatActivation&);
    void OnGreatPersonActivated_AttachGameEffects(EventRules&, const GreatPeople::GreatActivation&,
                                                 const Unit*, Id person);
    Unsubscribe WhenUnitMoves(GameCore::Player::ComponentID, Movement::Callback);
    Unsubscribe WhenPlayerUnitMoves(Id owner, Movement::Callback);

private:
    std::vector<Unsubscribe> handles_;
    std::map<std::uint64_t, Movement> unit_events_;
    std::map<Id, Movement> player_events_;
    Unsubscribe unit_moved_, player_moved_;
};

} // namespace Simulation::Modifiers
