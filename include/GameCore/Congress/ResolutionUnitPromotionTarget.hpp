#pragma once

#include "XP2/Types.hpp"
#include "Simulation/Congress/TypedResolutionTarget.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionUnitPromotionTarget final
    : public Simulation::Congress::TypedResolutionTarget<UnitPromotionClassTypes, Simulation::Congress::TargetKind::promotion_class> {
public:
    // Linux XP2 RVA 0x2c5f380
    ResolutionUnitPromotionTarget() = default;
    // Linux XP2 RVA 0x2c62e20
    ~ResolutionUnitPromotionTarget() = default;

    const char* GetResolutionTypeString() const override;

protected:
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
