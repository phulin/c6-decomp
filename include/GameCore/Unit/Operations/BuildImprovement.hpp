#pragma once

#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace Simulation::Builder { struct Preview; }

namespace GameCore::Unit::Operations {

class BuildImprovement final : public BaseHandler {
    using Id = std::int32_t;
    using World = GameCore::Map::Improvement::Builder;
    using Parameters = Simulation::SkipTurn::Parameters;
    World& world;

public:
    struct ClassParameters final : Parameters {
        Simulation::UnitOperations::Improvements definitions;
        explicit ClassParameters(const World&);
        ~ClassParameters() override;
        bool Read(const Simulation::UnitOperations::Arguments&) override;
        bool Write(::Data::TypedVariantMap&) const;
        void WriteStream(std::ostream&) const override;
        void ReadStream(std::istream&) override;
        std::string toString() const;
    };

    explicit BuildImprovement(World&);
    ~BuildImprovement() override;
    static bool Register(Simulation::UnitOperations::Registry&, World&);
    static std::unique_ptr<BuildImprovement> Create(World&);
    static Id GetOperationType(const Simulation::SkipTurn::Context&);
    static Types::TypeHash GetOperationHash();
    static Id GetRequestImprovementType(const Simulation::SkipTurn::Request&);
    void SetAsRequestImprovementType(Simulation::SkipTurn::Request*, Id) const;
    static bool MakeRequest(const Simulation::SkipTurn::Context&, Id, Simulation::SkipTurn::Request&);
    std::shared_ptr<Parameters> MakeParameters() const override;
    static ClassParameters* EditParameters(Parameters*);
    static const ClassParameters* GetParameters(const Parameters*);
    Id GetBestValidImprovement(const GameCore::Map::IInstance::Plot*, const GameCore::Unit::Instance&, Id) const;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool) const override;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool, Simulation::Builder::Preview*) const;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool, Simulation::UnitOperations::Results*) const override;
    void Start(GameCore::Unit::Operations::Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
};

} // namespace GameCore::Unit::Operations
