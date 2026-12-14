#pragma once

#include "GameCore/Messages/CityCommand.hpp"

namespace GameCore::City::Commands {

class Destroy : public BaseHandler {
public:
    using ClassParameters = Simulation::CityCommandRequests::Destroy;
    static void Register(Manager&);
    static std::unique_ptr<Destroy> Create();
    Destroy();
    ~Destroy() override;
    bool Supported() const override { return true; }
    std::shared_ptr<Payload> NewParameters() const override;
    bool UpdatesBlocking(const Simulation::CityCommandManager&) const override;
    bool CanStart(const Simulation::CityCommandManager&, const Simulation::CityCommand&, bool, Simulation::CityCommandResults*) const override;
    bool Start(const Simulation::CityCommandManager&, const Simulation::CityCommand&) const override;
};

namespace XP1 {

class Destroy final : public GameCore::City::Commands::Destroy {
public:
    static std::unique_ptr<Destroy> Create();
    Destroy();
    ~Destroy() override;
    bool CanStart(const Simulation::CityCommandManager&, const Simulation::CityCommand&, bool, Simulation::CityCommandResults*) const override;
    bool Start(const Simulation::CityCommandManager&, const Simulation::CityCommand&) const override;
};

} // namespace XP1
} // namespace GameCore::City::Commands
