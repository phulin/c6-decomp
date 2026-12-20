#pragma once

#include "XP2/Types.hpp"
#include "Simulation/Congress/TypedResolutionTarget.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionGovernorTarget final
    : public Simulation::Congress::TypedResolutionTarget<GovernorTypes, Simulation::Congress::TargetKind::governor> {
public:
    // Linux XP2 RVA 0x2c5f500
    ResolutionGovernorTarget() = default;
    // Linux XP2 RVA 0x2c63820
    ~ResolutionGovernorTarget() = default;

    const char* GetResolutionTypeString() const override;

protected:
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
