#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Congress/Manager.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionUnitOperationTarget : public GameCore::Congress::ResolutionTarget {
public:
    // XP2 declaration 0x2c5ec60
    virtual String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5edc0
    // DWARF: virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, std::vector<std::string> & output) const;
    // XP2 declaration 0x2c5ee80
    // DWARF: virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, std::vector<std::string> & output) const;
    // XP2 declaration 0x2c5f0f0
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    virtual void GetChosenTargetNames(std::array<std::string, 64> & output) const;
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
    std::array<GameCore::UnitOperationTypes, 64> m_chosenTargets;  // 0xc
    std::array<std::vector<GameCore::UnitOperationTypes>, 64> m_possibleTargets;  // 0x110
};

} // namespace GameCore::Congress
