#pragma once

#include "GameCore/City/Commands/XP1/Purchase.hpp"

namespace GameCore::City::Commands::XP2 {

class Purchase : public GameCore::City::Commands::XP1::Purchase {
public:
    static std::unique_ptr<Purchase> Create();
    Purchase();
    ~Purchase() override;
    bool CanStart(const Simulation::CityCommandManager&, const Simulation::CityCommand&, bool, Simulation::CityCommandResults*) const override;
    bool Start(const Simulation::CityCommandManager&, const Simulation::CityCommand&) const override;
};

} // namespace GameCore::City::Commands::XP2
