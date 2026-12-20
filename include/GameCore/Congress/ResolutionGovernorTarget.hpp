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

    // XP2 declaration 0x2c5d0a0
    String::Basic GetTargetStringForUI() const override;
    // XP2 declaration 0x2c5d200
    void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Options<String::Basic>& output) const override;
    // XP2 declaration 0x2c5d2c0
    void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Options<String::Basic>& output) const override;
    // XP2 declaration 0x2c5d530
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    void GetChosenTargetNames(std::array<std::string, 64> & output) const override;
protected:
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
