#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace Simulation::Requirements { struct Scenario; }

namespace GameEffects::Requirements {

class CityIsOriginalCapital : public GameEffects::Requirements::ConstRequirement {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    Simulation::Requirements::Scenario& data_;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
public:
    ~CityIsOriginalCapital() override;
    explicit CityIsOriginalCapital(Simulation::Requirements::Scenario&);
};

} // namespace GameEffects::Requirements
