#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace Simulation::Requirements { struct Scenario; }

namespace GameEffects::Requirements {

class GameIsMultiplayer : public GameEffects::Requirements::SimpleRequirement {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit GameIsMultiplayer(Simulation::Requirements::Scenario&);
    ~GameIsMultiplayer() override;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
private:
    Simulation::Requirements::Scenario& data_;
};

} // namespace GameEffects::Requirements
