#pragma once

#include "XP2/Types.hpp"
#include "Simulation/Congress/TypedResolutionTarget.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionYieldTarget final
    : public Simulation::Congress::TypedResolutionTarget<YieldTypes, Simulation::Congress::TargetKind::yield> {
public:
    // Linux XP2 RVA 0x2c5f530
    ResolutionYieldTarget() = default;
    // Linux XP2 RVA 0x2c63960
    ~ResolutionYieldTarget() = default;

    // Linux XP2 RVA 0x2c5d730
    const char* GetResolutionTypeString() const override { return "YieldType"; }

    // XP2 declaration 0x2c5d790
    String::Basic GetTargetStringForUI() const override;
    // XP2 declaration 0x2c5d8f0
    // DWARF: virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, std::vector<std::string> & output) const override;
    // XP2 declaration 0x2c5d9b0
    // DWARF: virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, std::vector<std::string> & output) const override;
    // XP2 declaration 0x2c5dc20
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    void GetChosenTargetNames(std::array<std::string, 64> & output) const override;
protected:
    // XP2 declaration 0x2c5dd40
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    // XP2 declaration 0x2c5dda0
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
