#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Congress/Manager.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionPlayerTarget : public GameCore::Congress::ResolutionTarget {
public:
    // XP2 declaration 0x2c584f0
    virtual String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c58620
    // DWARF: virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, std::vector<std::string> & output) const;
    // XP2 declaration 0x2c586e0
    // DWARF: virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, std::vector<std::string> & output) const;
    // XP2 declaration 0x2c58910
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    virtual void GetChosenTargetNames(std::array<std::string, 64> & output) const;
protected:
    // XP2 declaration 0x2c58a60
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c58ac0
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);
public:
    // XP2 declaration 0x2c5f2f0
    ResolutionPlayerTarget();
    // XP2 declaration 0x2c62a60
    ~ResolutionPlayerTarget();
private:
    GameCore::PlayerTypes m_player;  // 0x8
    std::array<GameCore::PlayerTypes, 64> m_chosenTargets;  // 0xc
    std::array<std::vector<GameCore::PlayerTypes>, 64> m_possibleTargets;  // 0x110
};

} // namespace GameCore::Congress
