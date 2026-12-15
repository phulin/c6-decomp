#pragma once

#include "GameCore/Interfaces/ICore.hpp"
#include "Simulation/Rule.hpp"

namespace GameCore::Rules {

class IInstance : public GameCore::Interfaces::ICore, public Simulation::Components::Rule {
public:
    IInstance();
    ~IInstance() override;
    virtual unsigned int GetID() const = 0;
    void Initialize() override = 0;
    void InitializePostLoad() override;
    void Uninitialize() override = 0;
};

} // namespace GameCore::Rules
