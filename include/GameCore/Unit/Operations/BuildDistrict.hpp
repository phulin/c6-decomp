#pragma once

#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"

namespace Simulation::DistrictConstruction { struct World; }

namespace GameCore::Unit::Operations {

class BuildDistrict final : public BaseHandler {
    using World = Simulation::DistrictConstruction::World;
    using Parameters = Simulation::SkipTurn::Parameters;
    using Id = std::int32_t;
    World& sites;

public:
    struct ClassParameters final : Parameters {
        const World& sites;
        Id district = 0;
        explicit ClassParameters(const World&);
        ~ClassParameters() override;
        bool Read(const Simulation::UnitOperations::Arguments&) override;
        void WriteStream(std::ostream&) const override;
        void ReadStream(std::istream&) override;
        std::string toString() const;
    };

    explicit BuildDistrict(World&);
    ~BuildDistrict() override;
    static bool Register(Simulation::UnitOperations::Registry&, World&);
    static std::unique_ptr<BuildDistrict> Create(World&);
    static Id GetOperationType(const Simulation::SkipTurn::Context&);
    static Types::TypeHash GetOperationHash();
    static Id GetRequestDistrictType(const std::shared_ptr<Parameters>&);
    static void SetAsRequestDistrictType(const std::shared_ptr<Parameters>&, Id);
    std::shared_ptr<Parameters> MakeParameters() const override;
    static ClassParameters* EditParameters(Parameters*);
    static const ClassParameters* GetParameters(const Parameters*);
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(GameCore::Unit::Operations::Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
};

} // namespace GameCore::Unit::Operations
