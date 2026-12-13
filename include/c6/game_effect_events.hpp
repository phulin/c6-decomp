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
};

} // namespace c6::modifiers
