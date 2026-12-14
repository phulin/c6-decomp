#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Congress/Manager.hpp"
#include <array>
#include <string>
#include <vector>

namespace GameCore::Congress {

class ResolutionResourceTarget : public GameCore::Congress::ResolutionTarget {
public:
    // XP2 declaration 0x2c59250
    virtual String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c593b0
    // DWARF: virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, std::vector<std::string> & output) const;
    // XP2 declaration 0x2c59470
    // DWARF: virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, std::vector<std::string> & output) const;
    // XP2 declaration 0x2c596e0
    // DWARF: virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    virtual void GetChosenTargetNames(std::array<std::string, 64> & output) const;
protected:
    // XP2 declaration 0x2c59800
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c59860
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);
public:
    // XP2 declaration 0x2c5f350
    ResolutionResourceTarget();
    // XP2 declaration 0x2c62ce0
    ~ResolutionResourceTarget();
private:
    GameCore::ResourceTypes m_resource;  // 0x8
    std::array<GameCore::ResourceTypes, 64> m_chosenTargets;  // 0xc
    std::array<std::vector<GameCore::ResourceTypes>, 64> m_possibleTargets;  // 0x110
};

} // namespace GameCore::Congress
