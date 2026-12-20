#pragma once

#include "XP2/Types.hpp"
#include "Simulation/Congress/TypedResolutionTarget.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionPolicyTarget final
    : public Simulation::Congress::TypedResolutionTarget<PolicyTypes, Simulation::Congress::TargetKind::policy> {
public:
    // Linux XP2 RVA 0x2c5f3e0
    ResolutionPolicyTarget() = default;
    // Linux XP2 RVA 0x2c630a0
    ~ResolutionPolicyTarget() = default;

    const char* GetResolutionTypeString() const override;

protected:
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
