#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Congress/Manager.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionGreatPersonClassTarget : public GameCore::Congress::ResolutionTarget {
public:
    // XP2 declaration 0x2c5c2c0
    virtual String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5c420
    // DWARF: virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, std::vector<std::string> & output) const;
    // XP2 declaration 0x2c5c4e0
    // DWARF: virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, std::vector<std::string> & output) const;
    // XP2 declaration 0x2c5c750
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    virtual void GetChosenTargetNames(std::array<std::string, 64> & output) const;
protected:
    // XP2 declaration 0x2c5c870
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5c8d0
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);
public:
    // XP2 declaration 0x2c5f4a0
    ResolutionGreatPersonClassTarget();
    // XP2 declaration 0x2c635a0
    ~ResolutionGreatPersonClassTarget();
private:
    GameCore::GreatPersonClassTypes m_greatPersonClass;  // 0x8
    std::array<GameCore::GreatPersonClassTypes, 64> m_chosenTargets;  // 0xc
    std::array<std::vector<GameCore::GreatPersonClassTypes>, 64> m_possibleTargets;  // 0x110
};

} // namespace GameCore::Congress
