#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace Simulation::Requirements { struct Scenario; }

namespace GameEffects::Requirements {

class PlayerLeaderTagMatches : public GameEffects::Requirements::ConstRequirement {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit PlayerLeaderTagMatches(Simulation::Requirements::Scenario&);
    ~PlayerLeaderTagMatches() override;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
private:
    Simulation::Requirements::Scenario& data_;
};

} // namespace GameEffects::Requirements
