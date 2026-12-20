#pragma once

#include "XP2/Types.hpp"
#include "Simulation/Congress/TypedResolutionTarget.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionMinorCivBonusTarget final
    : public Simulation::Congress::TypedResolutionTarget<MinorCivBonusTypes, Simulation::Congress::TargetKind::minor_civ_bonus> {
public:
    // Linux XP2 RVA 0x2c5f4d0
    ResolutionMinorCivBonusTarget() = default;
    // Linux XP2 RVA 0x2c636e0
    ~ResolutionMinorCivBonusTarget() = default;

    const char* GetResolutionTypeString() const override;

protected:
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
