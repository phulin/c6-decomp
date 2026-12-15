#pragma once

#include "GameCore/City/Operations/Manager.hpp"

namespace GameCore::City::Operations {

// CityBuildOperation binds the native static request helpers to one game.
class Build : public BaseHandler {
public:
    static std::unique_ptr<Build> Create();
    Build();
    ~Build() override;
    virtual bool CanStart(const Simulation::CityBuildOperation&, const GameCore::City::BuildQueue&, const Simulation::BuildRequest&,
                          bool, Simulation::ProductionDiagnostics*) const;
    virtual bool Start(const Simulation::CityBuildOperation&, GameCore::City::BuildQueue&, const Simulation::BuildRequest&) const;
};

namespace XP2 {
class Build : public GameCore::City::Operations::Build {
public:
    static std::unique_ptr<Build> Create();
    Build();
    ~Build() override;
    bool CanStart(const Simulation::CityBuildOperation&, const GameCore::City::BuildQueue&, const Simulation::BuildRequest&,
                  bool, Simulation::ProductionDiagnostics*) const override;
    bool Start(const Simulation::CityBuildOperation&, GameCore::City::BuildQueue&, const Simulation::BuildRequest&) const override;
};
} // namespace XP2

} // namespace GameCore::City::Operations
