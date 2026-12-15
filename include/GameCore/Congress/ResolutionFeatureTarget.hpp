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

    // Linux XP2 RVA 0x2c5e510
    const char* GetResolutionTypeString() const override { return "FeatureType"; }

    // XP2 declaration 0x2c5e570
    String::Basic GetTargetStringForUI() const override;
    // XP2 declaration 0x2c5e6d0
    // DWARF: virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, std::vector<std::string> & output) const override;
    // XP2 declaration 0x2c5e790
    // DWARF: virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, std::vector<std::string> & output) const override;
    // XP2 declaration 0x2c5ea00
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    void GetChosenTargetNames(std::array<std::string, 64> & output) const override;
protected:
    // XP2 declaration 0x2c5eb20
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    // XP2 declaration 0x2c5eb80
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
