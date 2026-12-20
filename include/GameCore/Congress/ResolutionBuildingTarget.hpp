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

    // XP2 declaration 0x2c5de80
    String::Basic GetTargetStringForUI() const override;
    // XP2 declaration 0x2c5dfe0
    void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Options<String::Basic>& output) const override;
    // XP2 declaration 0x2c5e0a0
    void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Options<String::Basic>& output) const override;
    // XP2 declaration 0x2c5e310
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    void GetChosenTargetNames(std::array<std::string, 64> & output) const override;
protected:
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
