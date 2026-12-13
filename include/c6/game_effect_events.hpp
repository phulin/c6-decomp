#pragma once

#include "c6/geometry.hpp"
#include "c6/modifiers.hpp"

namespace c6 { struct NotificationTarget; }
namespace c6::initialization { struct StartingUnit; }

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

class GameEventHandler {
public:
    using Unit = initialization::StartingUnit;
    using Movement = requirements::Signal<const Unit&, PlotCoord, PlotCoord>;
    GameEventHandler() = default;
    GameEventHandler(const GameEventHandler&) = delete;
    ~GameEventHandler();
    void Listen(Unsubscribe);
    void BindMovement(Movement&);
    Unsubscribe WhenUnitMoves(NotificationTarget, Movement::Callback);
    Unsubscribe WhenPlayerUnitMoves(Id owner, Movement::Callback);

private:
    std::vector<Unsubscribe> handles_;
    std::map<std::uint64_t, Movement> unit_events_;
    std::map<Id, Movement> player_events_;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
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
    // XP2 declaration 0x23e6aa0  stock behavior
    void OnAllianceLeveled_ReapplyGameEffects(GameCore::Player::Instance & playera, GameCore::Player::Instance & playerb, int newLevel);
    // XP2 declaration 0x23e6580  stock behavior
    void OnAllianceStarted_AttachGameEffects(const GameEffects::AllianceReference & alliance);
    // XP2 declaration 0x23e68c0  stock behavior
    void OnAllianceEnded_DetachGameEffects(const GameEffects::AllianceReference & alliance);
    // XP2 declaration 0x23e2a80  stock behavior
    void OnPlayerInitialized_AttachGameEffects(const GameEffects::PlayerReference & player);
    // XP2 declaration 0x23e2db0  stock conditional
    void OnPlayerAgendaAdded_AttachGameEffects(const GameEffects::PlayerReference & player, GameCore::AgendaTypes agenda, GameCore::DiplomaticVisibilityTypes visibility);
    // XP2 declaration 0x23e3490  stock behavior
    void OnGameStarted_AttachGameEffects();
    // XP2 declaration 0x23e5370  stock behavior
    void OnGreatPersonActivated_AttachGameEffects(GameCore::Unit::Instance * unit, GameCore::GreatPersonIndividualTypes greatPerson);
    // XP2 declaration 0x23e6ff0
    void OnPrideMomentComplimented_AttachGameEffects(int momentID, GameCore::MomentTypes momentType, GameCore::PlayerTypes player, GameCore::PlayerTypes recipient);
    // XP2 declaration 0x23e72c0  stock behavior
    void OnPlotAnnexed_ReapplyGameEffects(GameCore::PlayerTypes ePlayer, GameCore::City::Instance * pkCity, GameCore::Map::Plot::Instance * pkPlot, GameCore::Player::CityID oldCityId);
    // XP2 declaration 0x23e77a0
    void OnGreatWorkAdded_AttachGameEffects(GameCore::City::Instance * pkCity, GameCore::GreatWorkTypes eGreatWork);
    // XP2 declaration 0x23e7a70
    void OnGreatWorkRemoved_DetachGameEffects(GameCore::City::Instance * pkCity, GameCore::GreatWorkTypes eGreatWork);
#endif // XP2 scaffold
};

} // namespace c6::modifiers
