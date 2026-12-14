#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Congress/Manager.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionPolicyTarget : public GameCore::Congress::ResolutionTarget {
public:
    // XP2 declaration 0x2c5a700
    virtual String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5a860
    // DWARF: virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, std::vector<std::string> & output) const;
    // XP2 declaration 0x2c5a920
    // DWARF: virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, std::vector<std::string> & output) const;
    // XP2 declaration 0x2c5ab90
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    virtual void GetChosenTargetNames(std::array<std::string, 64> & output) const;
protected:
    // XP2 declaration 0x2c5acb0
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5ad10
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);
public:
    // XP2 declaration 0x2c5f3e0
    ResolutionPolicyTarget();
    // XP2 declaration 0x2c630a0
    ~ResolutionPolicyTarget();
private:
    GameCore::PolicyTypes m_policy;  // 0x8
    std::array<GameCore::PolicyTypes, 64> m_chosenTargets;  // 0xc
    std::array<std::vector<GameCore::PolicyTypes>, 64> m_possibleTargets;  // 0x110
};

} // namespace GameCore::Congress
