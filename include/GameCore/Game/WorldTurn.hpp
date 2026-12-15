#pragma once

#include "XP2/Types.hpp"

#include "Simulation/Component.hpp"

namespace GameCore::Map::Component {

struct IInstance : Simulation::Components::CoreComponent<GameCore::Map::IInstance> {
    explicit IInstance(GameCore::Map::IInstance*);
    ~IInstance() override = 0;
    void DoTurn() override;
    void Update() override;
    // XP2 declaration 0x2a426c0
    bool RestoreVisualState(GameCore::Map::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2a426d0
    bool InitializeVisualState(GameCore::Map::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2a426e0
    bool Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize);
    // XP2 declaration 0x2a426f0
    bool Write(Serialization::OStream & saveTo) const;
};

} // namespace GameCore::Map::Component
