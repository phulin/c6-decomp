#pragma once

#include "XP2/Types.hpp"
#include "Simulation/Congress/TypedResolutionTarget.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionDistrictTarget final
    : public Simulation::Congress::TypedResolutionTarget<DistrictTypes, Simulation::Congress::TargetKind::district> {
public:
    // Linux XP2 RVA 0x2c5f3b0
    ResolutionDistrictTarget() = default;
    // Linux XP2 RVA 0x2c62f60
    ~ResolutionDistrictTarget() = default;

    const char* GetResolutionTypeString() const override;

protected:
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
