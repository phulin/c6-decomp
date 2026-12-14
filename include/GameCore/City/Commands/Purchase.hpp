#pragma once

#include "GameCore/Messages/CityCommand.hpp"

namespace GameCore::City::Commands {

class Purchase : public BaseHandler {
public:
    static std::unique_ptr<Purchase> Create();
    Purchase();
    ~Purchase() override;
    bool CanStart(const Simulation::CityCommandManager&, const Simulation::CityCommand&, bool, Simulation::CityCommandResults*) const override;
    bool Start(const Simulation::CityCommandManager&, const Simulation::CityCommand&) const override;

    using ClassParameters = Simulation::CityCommandRequests::PurchaseBase;
    static void Register(Manager&);
    std::shared_ptr<Payload> NewParameters() const override;
    bool Supported() const override { return true; }
    bool UpdatesBlocking(const Simulation::CityCommandManager&) const override;
    ClassParameters* EditParameters(Payload*) const;
    const ClassParameters* GetParameters(const Payload*) const;
    static bool MakeRequest(const Manager&, Id building, Simulation::CityCommandRequests::Request&);
    static bool MakeRequest(const Manager&, Id unit, Id formation, Simulation::CityCommandRequests::Request&);
protected:
    static Payload* Prepare(const Manager&, Simulation::CityCommandRequests::Request&);
};

} // namespace GameCore::City::Commands
