#pragma once

#include "XP2/Types.hpp"
#include "Simulation/Congress/TypedResolutionTarget.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionGreatWorkObjectTarget final
    : public Simulation::Congress::TypedResolutionTarget<GreatWorkObjectTypes, Simulation::Congress::TargetKind::great_work_object> {
public:
    // Linux XP2 RVA 0x2c5f470
    ResolutionGreatWorkObjectTarget() = default;
    // Linux XP2 RVA 0x2c63460
    ~ResolutionGreatWorkObjectTarget() = default;

    // Linux XP2 RVA 0x2c5bb70
    const char* GetResolutionTypeString() const override { return "GreatWorkObjectType"; }

    // XP2 declaration 0x2c5bbd0
    String::Basic GetTargetStringForUI() const override;
    // XP2 declaration 0x2c5bd30
    // DWARF: virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, std::vector<std::string> & output) const override;
    // XP2 declaration 0x2c5bdf0
    // DWARF: virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, std::vector<std::string> & output) const override;
    // XP2 declaration 0x2c5c060
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    void GetChosenTargetNames(std::array<std::string, 64> & output) const override;
protected:
    // XP2 declaration 0x2c5c180
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    // XP2 declaration 0x2c5c1e0
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
