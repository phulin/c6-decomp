#pragma once

#include "XP2/Types.hpp"
#include "Simulation/Congress/TypedResolutionTarget.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionBuildingTarget final
    : public Simulation::Congress::TypedResolutionTarget<BuildingTypes, Simulation::Congress::TargetKind::building> {
public:
    // Linux XP2 RVA 0x2c5f560
    ResolutionBuildingTarget() = default;
    // Linux XP2 RVA 0x2c63aa0
    ~ResolutionBuildingTarget() = default;

    const char* GetResolutionTypeString() const override;

protected:
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
