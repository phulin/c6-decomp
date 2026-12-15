#pragma once

#include "XP2/Types.hpp"
#include "Simulation/Congress/TypedResolutionTarget.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionResourceTarget final
    : public Simulation::Congress::TypedResolutionTarget<ResourceTypes, Simulation::Congress::TargetKind::resource> {
public:
    // Linux XP2 RVA 0x2c5f350
    ResolutionResourceTarget() = default;
    // Linux XP2 RVA 0x2c62ce0
    ~ResolutionResourceTarget() = default;

    // Linux XP2 RVA 0x2c591f0
    const char* GetResolutionTypeString() const override { return "ResourceType"; }

    // XP2 declaration 0x2c59250
    String::Basic GetTargetStringForUI() const override;
    // XP2 declaration 0x2c593b0
    // DWARF: virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, std::vector<std::string> & output) const override;
    // XP2 declaration 0x2c59470
    // DWARF: virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, std::vector<std::string> & output) const override;
    // XP2 declaration 0x2c596e0
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    void GetChosenTargetNames(std::array<std::string, 64> & output) const override;
protected:
    // XP2 declaration 0x2c59800
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    // XP2 declaration 0x2c59860
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
