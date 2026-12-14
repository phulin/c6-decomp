#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Congress/ResolutionTarget.hpp"

namespace xp2::GameCore::Congress {

class ResolutionGovernorTarget : public GameCore::Congress::ResolutionTarget {
public:
    // XP2 declaration 0x2c5d0a0
    virtual String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5d200
    // DWARF: virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const;
    // XP2 declaration 0x2c5d2c0
    // DWARF: virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const;
    // XP2 declaration 0x2c5d530
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    virtual void GetChosenTargetNames(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const;
protected:
    // XP2 declaration 0x2c5d650
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5d6b0
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);
public:
    // XP2 declaration 0x2c5f500
    ResolutionGovernorTarget();
    // XP2 declaration 0x2c63820
    ~ResolutionGovernorTarget();
private:
    GameCore::GovernorTypes m_governor;  // 0x8
    xp2::Type<"Types::StaticArray<GameCore::GovernorTypes, 64>"> m_chosenTargets;  // 0xc
    xp2::Type<"Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1, 0> >, 64>"> m_possibleTargets;  // 0x110
};

} // namespace xp2::GameCore::Congress
