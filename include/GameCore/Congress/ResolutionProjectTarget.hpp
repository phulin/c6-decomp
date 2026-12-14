#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Congress/Manager.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionProjectTarget : public GameCore::Congress::ResolutionTarget {
public:
    // XP2 declaration 0x2c5b4e0
    virtual String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5b640
    // DWARF: virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, std::vector<std::string> & output) const;
    // XP2 declaration 0x2c5b700
    // DWARF: virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, std::vector<std::string> & output) const;
    // XP2 declaration 0x2c5b970
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    virtual void GetChosenTargetNames(std::array<std::string, 64> & output) const;
protected:
    // XP2 declaration 0x2c5ba90
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5baf0
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);
public:
    // XP2 declaration 0x2c5f440
    ResolutionProjectTarget();
    // XP2 declaration 0x2c63320
    ~ResolutionProjectTarget();
private:
    GameCore::ProjectTypes m_project;  // 0x8
    std::array<GameCore::ProjectTypes, 64> m_chosenTargets;  // 0xc
    std::array<std::vector<GameCore::ProjectTypes>, 64> m_possibleTargets;  // 0x110
};

} // namespace GameCore::Congress
