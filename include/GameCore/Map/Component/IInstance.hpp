#pragma once

#include "XP2/Types.hpp"

#include "CoreComponent.hpp"
#include "Simulation/Component.hpp"

namespace GameCore::Map::Component {

struct IInstance : CoreComponent<GameCore::Map::IInstance>, public Simulation::Components::Component {
    explicit IInstance(GameCore::Map::IInstance*);
    ~IInstance() override = 0;
    using Simulation::Components::Component::Initialize;
    void Initialize(GameCore::Map::IInstance* owner) override { parent = owner; Initialize(); }
    void Uninitialize() override { Simulation::Components::Component::Uninitialize(); }
    void Reset() override {}
    void DoTurn() override;
    void Update() override;
    // XP2 declaration 0x2a426c0
    bool RestoreVisualState(GameCore::Map::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2a426d0
    bool InitializeVisualState(GameCore::Map::Component::VisualStateSequence eSequence);
    virtual bool Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize);
    virtual bool Write(Serialization::OStream & saveTo) const;
};

} // namespace GameCore::Map::Component
