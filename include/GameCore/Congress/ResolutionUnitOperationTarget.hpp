#pragma once

#include "XP2/Types.hpp"
#include "Simulation/Congress/TypedResolutionTarget.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionUnitOperationTarget final
    : public Simulation::Congress::TypedResolutionTarget<UnitOperationTypes, Simulation::Congress::TargetKind::unit_operation> {
public:
    // Linux XP2 RVA 0x2c5f5c0
    ResolutionUnitOperationTarget() = default;
    // Linux XP2 RVA 0x2c63d20
    ~ResolutionUnitOperationTarget() = default;

    const char* GetResolutionTypeString() const override;

    // XP2 declaration 0x2c5ec60
    String::Basic GetTargetStringForUI() const override;
    // XP2 declaration 0x2c5edc0
    void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Options<String::Basic>& output) const override;
    // XP2 declaration 0x2c5ee80
    void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Options<String::Basic>& output) const override;
    // XP2 declaration 0x2c5f0f0
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    void GetChosenTargetNames(std::array<std::string, 64> & output) const override;
protected:
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
