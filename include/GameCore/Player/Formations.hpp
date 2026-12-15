#pragma once

#include "GameCore/Configuration/Player/SlotOrder.hpp"
#include "GameCore/Formation/State.hpp"

#include <cstdint>
#include <map>

namespace GameCore::Player {

// Component IDs retain their generation for reports. Iteration follows the
// recycled slot number, while Find ignores the generation.
class Formations : private std::map<Simulation::Movement::Id, GameCore::Formation::Instance, Simulation::Initialization::SlotOrder> {
    using List = std::map<Simulation::Movement::Id, GameCore::Formation::Instance, Simulation::Initialization::SlotOrder>;
public:
    Formations(std::int32_t player = -1);
    void Initialize(std::int32_t player);
    void Reset();
    void Uninitialize();
    GameCore::Formation::Instance* CreateAt(Simulation::Movement::Id id);
    [[nodiscard]] Simulation::Movement::Id Capacity() const;
    void Clear();
    void Destroy();
    void Reserve(Simulation::Movement::Id count);
    GameCore::Formation::Instance* AddAt(Simulation::Movement::Id id);
    void SetSlotID(Simulation::Movement::Id slot, Simulation::Movement::Id id);
    [[nodiscard]] const GameCore::Formation::Instance* Find(Simulation::Movement::Id id) const;
    [[nodiscard]] List::iterator Begin();
    [[nodiscard]] List::iterator End();
    using List::at;
    using List::operator[];
    using List::begin;
    using List::end;
    using List::contains;
    using List::find;
    using List::try_emplace;
    using List::erase;
    using List::size;
    using List::empty;

    std::int32_t owner;
    Simulation::Initialization::ComponentSlots slots{};

public:
    // XP2 declaration 0x2b04de0
    void Destruct();
};

} // namespace GameCore::Player
