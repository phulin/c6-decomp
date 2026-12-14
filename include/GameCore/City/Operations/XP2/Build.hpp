#pragma once

#include "GameCore/City/BuildQueue.hpp"

namespace GameCore::City::Operations {

// CityBuildOperation binds the native static request helpers to one game.
class Build : public BaseHandler {
public:
    static std::unique_ptr<Build> Create();
    Build();
    ~Build() override;
    virtual bool CanStart(const c6::CityBuildOperation&, const c6::CityBuildQueue&, const c6::BuildRequest&,
                          bool, c6::ProductionDiagnostics*) const;
    virtual bool Start(const c6::CityBuildOperation&, c6::CityBuildQueue&, const c6::BuildRequest&) const;
};

namespace XP2 {
class Build : public GameCore::City::Operations::Build {
public:
    static std::unique_ptr<Build> Create();
    Build();
    ~Build() override;
    bool CanStart(const c6::CityBuildOperation&, const c6::CityBuildQueue&, const c6::BuildRequest&,
                  bool, c6::ProductionDiagnostics*) const override;
    bool Start(const c6::CityBuildOperation&, c6::CityBuildQueue&, const c6::BuildRequest&) const override;
};
} // namespace XP2

} // namespace GameCore::City::Operations
