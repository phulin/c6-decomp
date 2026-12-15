#pragma once

#include "GameCore/Interfaces/ICore.hpp"
#include "Simulation/Rule.hpp"

namespace GameCore::Rules {

class IInstance : public GameCore::Interfaces::ICore, public Simulation::Components::Rule {
public:
    IInstance();
    ~IInstance() override;
    // Simulator rule adapters have a single rule identity.
    bool IsKindOf(unsigned int uiType) const override;
    bool IsFinalKindOf(unsigned int uiType) const override;
    virtual unsigned int GetID() const = 0;
    void Initialize() override = 0;
    void InitializePostLoad() override;
    void Uninitialize() override = 0;
};

} // namespace GameCore::Rules
