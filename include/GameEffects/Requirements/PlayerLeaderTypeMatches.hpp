#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace Simulation::Requirements { struct Scenario; }

namespace GameEffects::Requirements {

class PlayerLeaderTypeMatches : public GameEffects::Requirements::ConstRequirement {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit PlayerLeaderTypeMatches(Simulation::Requirements::Scenario&);
    ~PlayerLeaderTypeMatches() override;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
private:
    Simulation::Requirements::Scenario& data_;
};

} // namespace GameEffects::Requirements
