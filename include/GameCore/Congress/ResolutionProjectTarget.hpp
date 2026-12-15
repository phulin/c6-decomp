#pragma once

#include "XP2/Types.hpp"
#include "Simulation/Congress/TypedResolutionTarget.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionProjectTarget final
    : public Simulation::Congress::TypedResolutionTarget<ProjectTypes, Simulation::Congress::TargetKind::project> {
public:
    // Linux XP2 RVA 0x2c5f440
    ResolutionProjectTarget() = default;
    // Linux XP2 RVA 0x2c63320
    ~ResolutionProjectTarget() = default;

    // Linux XP2 RVA 0x2c5b480
    const char* GetResolutionTypeString() const override { return "ProjectType"; }

    // XP2 declaration 0x2c5b4e0
    String::Basic GetTargetStringForUI() const override;
    // XP2 declaration 0x2c5b640
    // DWARF: virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, std::vector<std::string> & output) const override;
    // XP2 declaration 0x2c5b700
    // DWARF: virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, std::vector<std::string> & output) const override;
    // XP2 declaration 0x2c5b970
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    void GetChosenTargetNames(std::array<std::string, 64> & output) const override;
protected:
    // XP2 declaration 0x2c5ba90
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    // XP2 declaration 0x2c5baf0
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
