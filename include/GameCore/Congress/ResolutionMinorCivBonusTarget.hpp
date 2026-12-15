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

    // Linux XP2 RVA 0x2c5c950
    const char* GetResolutionTypeString() const override { return "MinorCivBonusType"; }

    // XP2 declaration 0x2c5c9b0
    String::Basic GetTargetStringForUI() const override;
    // XP2 declaration 0x2c5cb10
    // DWARF: virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, std::vector<std::string> & output) const override;
    // XP2 declaration 0x2c5cbd0
    // DWARF: virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, std::vector<std::string> & output) const override;
    // XP2 declaration 0x2c5ce40
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    void GetChosenTargetNames(std::array<std::string, 64> & output) const override;
protected:
    // XP2 declaration 0x2c5cf60
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    // XP2 declaration 0x2c5cfc0
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
