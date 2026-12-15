#pragma once

#include "XP2/Types.hpp"
#include "Simulation/Congress/TypedResolutionTarget.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionGreatPersonClassTarget final
    : public Simulation::Congress::TypedResolutionTarget<GreatPersonClassTypes, Simulation::Congress::TargetKind::great_person_class> {
public:
    // Linux XP2 RVA 0x2c5f4a0
    ResolutionGreatPersonClassTarget() = default;
    // Linux XP2 RVA 0x2c635a0
    ~ResolutionGreatPersonClassTarget() = default;

    // Linux XP2 RVA 0x2c5c260
    const char* GetResolutionTypeString() const override { return "GreatPersonClassType"; }

    // XP2 declaration 0x2c5c2c0
    String::Basic GetTargetStringForUI() const override;
    // XP2 declaration 0x2c5c420
    // DWARF: virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, std::vector<std::string> & output) const override;
    // XP2 declaration 0x2c5c4e0
    // DWARF: virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, std::vector<std::string> & output) const override;
    // XP2 declaration 0x2c5c750
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    void GetChosenTargetNames(std::array<std::string, 64> & output) const override;
protected:
    // XP2 declaration 0x2c5c870
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    // XP2 declaration 0x2c5c8d0
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
