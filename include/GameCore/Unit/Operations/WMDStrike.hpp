#pragma once

#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"

namespace GameCore::Unit::Operations {

class WMDStrike final : public Simulation::UnitOperations::PreviewHandler {
public:
    struct ClassParameters final : Simulation::SkipTurn::Parameters {
        ClassParameters();
        ~ClassParameters() override;
        bool Write(Serialization::OStream&) const;
        bool Read(Serialization::IStream&);
        bool Read(const ::Data::TypedVariantMap&);
        bool Read(const Simulation::UnitOperations::Arguments&) override;
        void WriteStream(std::ostream&) const override;
        void ReadStream(std::istream&) override;
        // XP2 declaration 0x2db9550
        std::string toString() const;

        WMDTypes eWMDType;
    };

    static bool Register(Simulation::UnitOperations::Registry&, Combat::Manager&);
    static std::unique_ptr<WMDStrike> Create(Combat::Manager&);
    // XP2 declaration 0x2db9420
    static UnitOperationTypes GetOperationType();
    explicit WMDStrike(Combat::Manager&);
    bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<PlotCoord>,
                  bool, Simulation::UnitOperations::Results*) const override;
    // XP2 declaration 0x2db9ad0
    static bool MakeRequest(WMDTypes, const PlotCoord&, Request*);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    static Types::TypeHash GetOperationHash();
    ~WMDStrike() override;
    ClassParameters* EditParameters(Simulation::SkipTurn::Parameters*) const;
    const ClassParameters* GetParameters(const Simulation::SkipTurn::Parameters*) const;
private:
    Combat::Manager& world;
};

} // namespace GameCore::Unit::Operations
