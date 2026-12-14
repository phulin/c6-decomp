#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Congress/ResolutionTarget.hpp"

namespace xp2::GameCore::Congress {

class ResolutionUnitPromotionTarget : public GameCore::Congress::ResolutionTarget {
public:
    // XP2 declaration 0x2c59920
    virtual String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c59a80
    // DWARF: virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const;
    // XP2 declaration 0x2c59b40
    // DWARF: virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const;
    // XP2 declaration 0x2c59db0
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    virtual void GetChosenTargetNames(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const;
protected:
    // XP2 declaration 0x2c59ed0
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c59f30
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);
public:
    // XP2 declaration 0x2c5f380
    ResolutionUnitPromotionTarget();
    // XP2 declaration 0x2c62e20
    ~ResolutionUnitPromotionTarget();
private:
    GameCore::UnitPromotionClassTypes m_promotionClass;  // 0x8
    xp2::Type<"Types::StaticArray<GameCore::UnitPromotionClassTypes, 64>"> m_chosenTargets;  // 0xc
    xp2::Type<"Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1, 0> >, 64>"> m_possibleTargets;  // 0x110
};

} // namespace xp2::GameCore::Congress
