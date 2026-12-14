#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Congress/ResolutionTarget.hpp"

namespace xp2::GameCore::Congress {

class ResolutionUnitOperationTarget : public GameCore::Congress::ResolutionTarget {
public:
    // XP2 declaration 0x2c5ec60
    virtual String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5edc0
    // DWARF: virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const;
    // XP2 declaration 0x2c5ee80
    // DWARF: virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const;
    // XP2 declaration 0x2c5f0f0
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    virtual void GetChosenTargetNames(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const;
protected:
    // XP2 declaration 0x2c5f210
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5f270
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);
public:
    // XP2 declaration 0x2c5f5c0
    ResolutionUnitOperationTarget();
    // XP2 declaration 0x2c63d20
    ~ResolutionUnitOperationTarget();
private:
    GameCore::UnitOperationTypes m_Operation;  // 0x8
    xp2::Type<"Types::StaticArray<GameCore::UnitOperationTypes, 64>"> m_chosenTargets;  // 0xc
    xp2::Type<"Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1, 0> >, 64>"> m_possibleTargets;  // 0x110
};

} // namespace xp2::GameCore::Congress
