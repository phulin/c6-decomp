#pragma once

#include "XP2/Types.hpp"
#include "Simulation/Congress/TypedResolutionTarget.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionGreatPersonClassTarget final
    : public Simulation::Congress::TypedResolutionTarget<GreatPersonClassTypes, Simulation::Congress::TargetKind::great_person_class> {
public:
    // Linux XP2 RVA 0x2c5f4a0
    ResolutionGreatPersonClassTarget() = default;
    // Linux XP2 RVA 0x2c635a0
    ~ResolutionGreatPersonClassTarget() = default;

    const char* GetResolutionTypeString() const override;

protected:
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
