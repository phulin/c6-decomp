#pragma once

#include "GameCore/City/Commands/Purchase.hpp"

namespace GameCore::City::Commands::XP1 {

class Purchase : public GameCore::City::Commands::Purchase {
public:
    static std::unique_ptr<Purchase> Create();
    Purchase();
    ~Purchase() override;
    bool CanStart(const Simulation::CityCommandManager&, const Simulation::CityCommand&, bool, Simulation::CityCommandResults*) const override;
    bool Start(const Simulation::CityCommandManager&, const Simulation::CityCommand&) const override;

    using ClassParameters = Simulation::CityCommandRequests::Purchase;
    static void Register(Manager&);
    std::shared_ptr<Payload> NewParameters() const override;
    static bool MakeRequest(const Manager&, Id district, Simulation::CityCommandRequests::Request&);
    static bool MakeRequest(const Manager&, Id district, const Simulation::PlotCoord&, Simulation::CityCommandRequests::Request&);
};

} // namespace GameCore::City::Commands::XP1
