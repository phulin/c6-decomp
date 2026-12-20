#pragma once

#include "XP2/Types.hpp"
#include "Simulation/Congress/TypedResolutionTarget.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionResourceTarget final
    : public Simulation::Congress::TypedResolutionTarget<ResourceTypes, Simulation::Congress::TargetKind::resource> {
public:
    // Linux XP2 RVA 0x2c5f350
    ResolutionResourceTarget() = default;
    // Linux XP2 RVA 0x2c62ce0
    ~ResolutionResourceTarget() = default;

    const char* GetResolutionTypeString() const override;

protected:
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
