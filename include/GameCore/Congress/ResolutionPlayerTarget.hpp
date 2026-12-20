#pragma once

#include "XP2/Types.hpp"
#include "Simulation/Congress/TypedResolutionTarget.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionPlayerTarget final
    : public Simulation::Congress::TypedResolutionTarget<PlayerTypes, Simulation::Congress::TargetKind::player> {
public:
    // Linux XP2 RVA 0x2c5f2f0
    ResolutionPlayerTarget() = default;
    // Linux XP2 RVA 0x2c62a60
    ~ResolutionPlayerTarget() = default;

    const char* GetResolutionTypeString() const override;

    // XP2 declaration 0x2c584f0
    String::Basic GetTargetStringForUI() const override;
    // XP2 declaration 0x2c58620
    void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Options<String::Basic>& output) const override;
    // XP2 declaration 0x2c586e0
    void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Options<String::Basic>& output) const override;
    // XP2 declaration 0x2c58910
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    void GetChosenTargetNames(std::array<std::string, 64> & output) const override;
protected:
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
