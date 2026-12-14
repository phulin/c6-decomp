#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Congress/ResolutionTarget.hpp"

namespace xp2::GameCore::Congress {

class ResolutionGreatWorkObjectTarget : public GameCore::Congress::ResolutionTarget {
public:
    // XP2 declaration 0x2c5bbd0
    virtual String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5bd30
    // DWARF: virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const;
    // XP2 declaration 0x2c5bdf0
    // DWARF: virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const;
    // XP2 declaration 0x2c5c060
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    virtual void GetChosenTargetNames(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const;
protected:
    // XP2 declaration 0x2c5c180
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5c1e0
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);
public:
    // XP2 declaration 0x2c5f470
    ResolutionGreatWorkObjectTarget();
    // XP2 declaration 0x2c63460
    ~ResolutionGreatWorkObjectTarget();
private:
    GameCore::GreatWorkObjectTypes m_greatWorkObject;  // 0x8
    xp2::Type<"Types::StaticArray<GameCore::GreatWorkObjectTypes, 64>"> m_chosenTargets;  // 0xc
    xp2::Type<"Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1, 0> >, 64>"> m_possibleTargets;  // 0x110
};

} // namespace xp2::GameCore::Congress
