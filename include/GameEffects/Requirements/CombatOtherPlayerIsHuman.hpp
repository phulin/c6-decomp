#pragma once

#include "GameEffects/Objects/PlotEvents.hpp"

namespace GameEffects::Requirements {

class CombatOtherPlayerIsHuman : public GameEffects::Requirements::SimpleRequirement {
public:
    explicit CombatOtherPlayerIsHuman(Simulation::Modifiers::Events::PlotEvents&);
    ~CombatOtherPlayerIsHuman() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
private:
    Simulation::Modifiers::Events::PlotEvents& data_;
};

} // namespace GameEffects::Requirements
