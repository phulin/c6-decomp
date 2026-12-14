#pragma once

#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"

namespace c6::district_placement { struct World; }

namespace GameCore::Unit::Operations {

class BuildDistrict final : public BaseHandler {
    using World = c6::district_placement::World;
    using Parameters = c6::skip_turn::Parameters;
    using Id = std::int32_t;
    World& sites;

public:
    struct ClassParameters final : Parameters {
        const World& sites;
        Id district = 0;
        explicit ClassParameters(const World&);
        ~ClassParameters() override;
        bool Read(const c6::unit_operations::Arguments&) override;
        void WriteStream(std::ostream&) const override;
        void ReadStream(std::istream&) override;
        std::string toString() const;
    };

    explicit BuildDistrict(World&);
    ~BuildDistrict() override;
    static bool Register(c6::unit_operations::Registry&, World&);
    static std::unique_ptr<BuildDistrict> Create(World&);
    static Id GetOperationType(const c6::skip_turn::Context&);
    static Types::TypeHash GetOperationHash();
    static Id GetRequestDistrictType(const std::shared_ptr<Parameters>&);
    static void SetAsRequestDistrictType(const std::shared_ptr<Parameters>&, Id);
    std::shared_ptr<Parameters> MakeParameters() const override;
    static ClassParameters* EditParameters(Parameters*);
    static const ClassParameters* GetParameters(const Parameters*);
    bool CanStart(const c6::skip_turn::Manager&, const c6::skip_turn::Operation&,
                  std::optional<c6::PlotCoord>, bool) const override;
    void Start(c6::skip_turn::Manager&, const Node&, c6::skip_turn::StartData&) const override;
};

} // namespace GameCore::Unit::Operations
