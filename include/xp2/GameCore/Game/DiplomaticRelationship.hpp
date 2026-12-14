#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game {

template<> class DiplomaticRelationship<xp2::Type<"GameCore::PlayerTypes">> {
public:
    // XP2 declaration 0x29874b0
    DiplomaticRelationship();
private:
    GameCore::PlayerTypes Value;  // 0x0
    int GameTurn;  // 0x4
};

template<> class DiplomaticRelationship<xp2::Type<"GameCore::TechTypes">> {
public:
    // XP2 declaration 0x2987cb0
    DiplomaticRelationship();
private:
    GameCore::TechTypes Value;  // 0x0
    int GameTurn;  // 0x4
};

template<> class DiplomaticRelationship<xp2::Type<"GameCore::WarTypes">> {
public:
    // XP2 declaration 0x2987d60
    DiplomaticRelationship();
private:
    GameCore::WarTypes Value;  // 0x0
    int GameTurn;  // 0x4
};

template<> class DiplomaticRelationship<xp2::Type<"bool">> {
public:
    // XP2 declaration 0x2987c40
    DiplomaticRelationship();
private:
    bool Value;  // 0x0
    int GameTurn;  // 0x4
};

template<> class DiplomaticRelationship<xp2::Type<"int">> {
public:
    // XP2 declaration 0x2987e80
    DiplomaticRelationship();
private:
    int Value;  // 0x0
    int GameTurn;  // 0x4
};

} // namespace xp2::GameCore::Game
