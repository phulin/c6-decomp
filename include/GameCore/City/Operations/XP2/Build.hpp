#pragma once

#include "GameCore/City/Operations/Manager.hpp"

namespace GameCore::City::Operations {

// CityBuildOperation binds the native static request helpers to one game.
class Build : public BaseHandler {
public:
    static std::unique_ptr<Build> Create();
    Build();
    ~Build() override;
    void Start(GameCore::City::Instance*, const Request&) override;
    bool Write(Serialization::OStream&, const Operation&) const override;
    bool Read(Serialization::IStream&, Operation&) override;
    std::shared_ptr<Simulation::BuildParameters> MakeParameters() const override;
    bool CanStart(const Simulation::CityBuildOperation&, const GameCore::City::BuildQueue&, const Simulation::BuildRequest&,
                          bool, Simulation::ProductionDiagnostics*) const override;
    virtual bool Start(const Simulation::CityBuildOperation&, GameCore::City::BuildQueue&, const Simulation::BuildRequest&) const;
};

namespace XP2 {
class Build : public GameCore::City::Operations::Build {
public:
    using GameCore::City::Operations::Build::Start;
    static std::unique_ptr<Build> Create();
    Build();
    ~Build() override;
    bool CanStart(const Simulation::CityBuildOperation&, const GameCore::City::BuildQueue&, const Simulation::BuildRequest&,
                  bool, Simulation::ProductionDiagnostics*) const override;
    bool Start(const Simulation::CityBuildOperation&, GameCore::City::BuildQueue&, const Simulation::BuildRequest&) const override;
};
} // namespace XP2

} // namespace GameCore::City::Operations
