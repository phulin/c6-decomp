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

    const char* GetResolutionTypeString() const override;

    // XP2 declaration 0x2c5b4e0
    String::Basic GetTargetStringForUI() const override;
    // XP2 declaration 0x2c5b640
    void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Options<String::Basic>& output) const override;
    // XP2 declaration 0x2c5b700
    void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Options<String::Basic>& output) const override;
    // XP2 declaration 0x2c5b970
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    void GetChosenTargetNames(std::array<std::string, 64> & output) const override;
protected:
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
