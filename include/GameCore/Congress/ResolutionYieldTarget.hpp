#pragma once

#include "XP2/Types.hpp"
#include "Simulation/Congress/TypedResolutionTarget.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionYieldTarget final
    : public Simulation::Congress::TypedResolutionTarget<YieldTypes, Simulation::Congress::TargetKind::yield> {
public:
    // Linux XP2 RVA 0x2c5f530
    ResolutionYieldTarget() = default;
    // Linux XP2 RVA 0x2c63960
    ~ResolutionYieldTarget() = default;

    const char* GetResolutionTypeString() const override;

protected:
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
