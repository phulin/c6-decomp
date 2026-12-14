#pragma once

#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "c6/unit_operations/unit_operations.hpp"

namespace c6::builder { struct Preview; }

namespace GameCore::Unit::Operations {

class BuildImprovement final : public BaseHandler {
    using Id = std::int32_t;
    using World = c6::builder::World;
    using Parameters = c6::skip_turn::Parameters;
    World& world;

public:
    struct ClassParameters final : Parameters {
        c6::unit_operations::Improvements definitions;
        explicit ClassParameters(const World&);
        ~ClassParameters() override;
        bool Read(const c6::unit_operations::Arguments&) override;
        bool Write(::Data::TypedVariantMap&) const;
        void WriteStream(std::ostream&) const override;
        void ReadStream(std::istream&) override;
        std::string toString() const;
    };

    explicit BuildImprovement(World&);
    ~BuildImprovement() override;
    static bool Register(c6::unit_operations::Registry&, World&);
    static std::unique_ptr<BuildImprovement> Create(World&);
    static Id GetOperationType(const c6::skip_turn::Context&);
    static Types::TypeHash GetOperationHash();
    static Id GetRequestImprovementType(const c6::skip_turn::Request&);
    void SetAsRequestImprovementType(c6::skip_turn::Request*, Id) const;
    static bool MakeRequest(const c6::skip_turn::Context&, Id, c6::skip_turn::Request&);
    std::shared_ptr<Parameters> MakeParameters() const override;
    static ClassParameters* EditParameters(Parameters*);
    static const ClassParameters* GetParameters(const Parameters*);
    Id GetBestValidImprovement(const c6::Map::Plot*, const c6::initialization::StartingUnit&, Id) const;
    bool CanStart(const c6::skip_turn::Manager&, const c6::skip_turn::Operation&,
                  std::optional<c6::PlotCoord>, bool) const override;
    bool CanStart(const c6::skip_turn::Manager&, const c6::skip_turn::Operation&,
                  std::optional<c6::PlotCoord>, bool, c6::builder::Preview*) const;
    bool CanStart(const c6::skip_turn::Manager&, const c6::skip_turn::Operation&,
                  std::optional<c6::PlotCoord>, bool, c6::unit_operations::Results*) const override;
    void Start(c6::skip_turn::Manager&, const Node&, c6::skip_turn::StartData&) const override;
};

} // namespace GameCore::Unit::Operations
