#pragma once

#include "XP2/Types.hpp"
#include "Simulation/Congress/TypedResolutionTarget.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionUnitPromotionTarget final
    : public Simulation::Congress::TypedResolutionTarget<UnitPromotionClassTypes, Simulation::Congress::TargetKind::promotion_class> {
public:
    // Linux XP2 RVA 0x2c5f380
    ResolutionUnitPromotionTarget() = default;
    // Linux XP2 RVA 0x2c62e20
    ~ResolutionUnitPromotionTarget() = default;

    // Linux XP2 RVA 0x2c598c0
    const char* GetResolutionTypeString() const override { return "UnitPromotionClass"; }

    // XP2 declaration 0x2c59920
    String::Basic GetTargetStringForUI() const override;
    // XP2 declaration 0x2c59a80
    // DWARF: virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, std::vector<std::string> & output) const override;
    // XP2 declaration 0x2c59b40
    // DWARF: virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, std::vector<std::string> & output) const override;
    // XP2 declaration 0x2c59db0
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    void GetChosenTargetNames(std::array<std::string, 64> & output) const override;
protected:
    // XP2 declaration 0x2c59ed0
    Serialization::OStream & Write(Serialization::OStream & saveTo) const override;
    // XP2 declaration 0x2c59f30
    Serialization::IStream & Read(Serialization::IStream & loadFrom) override;
};

} // namespace GameCore::Congress
