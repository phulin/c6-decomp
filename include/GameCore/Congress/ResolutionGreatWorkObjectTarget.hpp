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

    const char* GetResolutionTypeString() const override;

    // XP2 declaration 0x2c5bbd0
    String::Basic GetTargetStringForUI() const override;
    // XP2 declaration 0x2c5bd30
    void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Options<String::Basic>& output) const override;
    // XP2 declaration 0x2c5bdf0
    void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Options<String::Basic>& output) const override;
    // XP2 declaration 0x2c5c060
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    void GetChosenTargetNames(std::array<std::string, 64> & output) const override;
protected:
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
