#pragma once

#include "XP2/Types.hpp"
#include "Simulation/Congress/TypedResolutionTarget.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionFeatureTarget final
    : public Simulation::Congress::TypedResolutionTarget<FeatureTypes, Simulation::Congress::TargetKind::feature> {
public:
    // Linux XP2 RVA 0x2c5f590
    ResolutionFeatureTarget() = default;
    // Linux XP2 RVA 0x2c63be0
    ~ResolutionFeatureTarget() = default;

    const char* GetResolutionTypeString() const override;

    // XP2 declaration 0x2c5e570
    String::Basic GetTargetStringForUI() const override;
    // XP2 declaration 0x2c5e6d0
    void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Options<String::Basic>& output) const override;
    // XP2 declaration 0x2c5e790
    void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Options<String::Basic>& output) const override;
    // XP2 declaration 0x2c5ea00
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    void GetChosenTargetNames(std::array<std::string, 64> & output) const override;
protected:
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
