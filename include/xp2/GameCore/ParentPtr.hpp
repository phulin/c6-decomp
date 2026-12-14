#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore {

template<> class ParentPtr<xp2::Type<"GameCore::Barbarian::Manager">> {
public:
    // XP2 declaration 0x263cd50
    ParentPtr();
    // XP2 declaration 0x263cd70
    ~ParentPtr();
    // XP2 declaration 0x263cd80
    ParentPtr(GameCore::Barbarian::Manager * ptr);
    // XP2 declaration 0x263cd90
    // DWARF: GameCore::ParentPtr<GameCore::Barbarian::Manager> & operator=(const GameCore::ParentPtr<GameCore::Barbarian::Manager> & rhs);
    ParentPtr<xp2::Type<"GameCore::Barbarian::Manager">> & operator=(const ParentPtr<xp2::Type<"GameCore::Barbarian::Manager">> & rhs);
    // XP2 declaration 0x263cdc0
    GameCore::Barbarian::Manager * operator->();
    // XP2 declaration 0x263cf70
    const GameCore::Barbarian::Manager * operator->() const;
private:
    GameCore::Barbarian::Manager * m_ptr;  // 0x0
};

template<> class ParentPtr<xp2::Type<"GameCore::City::Instance">> {
public:
    // XP2 declaration 0x20e2390
    // DWARF: ParentPtr(const GameCore::ParentPtr<GameCore::City::Instance> & rhs);
    ParentPtr(const ParentPtr<xp2::Type<"GameCore::City::Instance">> & rhs);
    // XP2 declaration 0x20e2450
    ~ParentPtr();
    // XP2 declaration 0x271a430
    const GameCore::City::Instance & operator*() const;
    // XP2 declaration 0x285f040
    ParentPtr(GameCore::City::Instance * ptr);
    // XP2 declaration 0x285f0e0
    const GameCore::City::Instance * get() const;
    // XP2 declaration 0x285f0f0
    // DWARF: GameCore::ParentPtr<GameCore::City::Instance> & operator=(const GameCore::ParentPtr<GameCore::City::Instance> & rhs);
    ParentPtr<xp2::Type<"GameCore::City::Instance">> & operator=(const ParentPtr<xp2::Type<"GameCore::City::Instance">> & rhs);
    // XP2 declaration 0x285f5c0
    GameCore::City::Instance * operator->();
    // XP2 declaration 0x285f630
    GameCore::City::Instance * edit();
    // XP2 declaration 0x285fa50
    const GameCore::City::Instance * operator->() const;
    // XP2 declaration 0x2860a90
    GameCore::City::Instance & operator*();
    // XP2 declaration 0x2868fc0
    bool IsNULL() const;
    // XP2 declaration 0x2868ff0
    ParentPtr();
    // XP2 declaration 0x2882d00
    // DWARF: bool operator!=(const GameCore::ParentPtr<GameCore::City::Instance> & a) const;
    bool operator!=(const ParentPtr<xp2::Type<"GameCore::City::Instance">> & a) const;
private:
    GameCore::City::Instance * m_ptr;  // 0x0
};

template<> class ParentPtr<xp2::Type<"GameCore::District::Instance">> {
public:
    // XP2 declaration 0x291cbc0
    ParentPtr(GameCore::District::Instance * ptr);
    // XP2 declaration 0x291cbd0
    // DWARF: GameCore::ParentPtr<GameCore::District::Instance> & operator=(const GameCore::ParentPtr<GameCore::District::Instance> & rhs);
    ParentPtr<xp2::Type<"GameCore::District::Instance">> & operator=(const ParentPtr<xp2::Type<"GameCore::District::Instance">> & rhs);
    // XP2 declaration 0x291cbe0
    ~ParentPtr();
    // XP2 declaration 0x291cbf0
    GameCore::District::Instance * operator->();
    // XP2 declaration 0x2921b10
    ParentPtr();
private:
    GameCore::District::Instance * m_ptr;  // 0x0
};

template<> class ParentPtr<xp2::Type<"GameCore::Player::Instance">> {
public:
    // XP2 declaration 0x20357b0
    const GameCore::Player::Instance * operator->() const;
    // XP2 declaration 0x2035ba0
    ParentPtr(GameCore::Player::Instance * ptr);
    // XP2 declaration 0x2035bb0
    // DWARF: GameCore::ParentPtr<GameCore::Player::Instance> & operator=(const GameCore::ParentPtr<GameCore::Player::Instance> & rhs);
    ParentPtr<xp2::Type<"GameCore::Player::Instance">> & operator=(const ParentPtr<xp2::Type<"GameCore::Player::Instance">> & rhs);
    // XP2 declaration 0x2035bc0
    ~ParentPtr();
    // XP2 declaration 0x20361d0
    GameCore::Player::Instance * edit();
    // XP2 declaration 0x20377d0
    // DWARF: bool operator!=(const GameCore::ParentPtr<GameCore::Player::Instance> & a) const;
    bool operator!=(const ParentPtr<xp2::Type<"GameCore::Player::Instance">> & a) const;
    // XP2 declaration 0x20377e0
    GameCore::Player::Instance * operator->();
    // XP2 declaration 0x2037940
    const GameCore::Player::Instance * get() const;
    // XP2 declaration 0x2037b00
    GameCore::Player::Instance & operator*();
    // XP2 declaration 0x2058f80
    ParentPtr();
    // XP2 declaration 0x2118d00
    bool IsNULL() const;
    // XP2 declaration 0x27cf380
    const GameCore::Player::Instance & operator*() const;
    // XP2 declaration 0x29509c0
    // DWARF: ParentPtr(const GameCore::ParentPtr<GameCore::Player::Instance> & rhs);
    ParentPtr(const ParentPtr<xp2::Type<"GameCore::Player::Instance">> & rhs);
private:
    GameCore::Player::Instance * m_ptr;  // 0x0
};

template<> class ParentPtr<xp2::Type<"GameCore::Unit::Instance">> {
public:
    // XP2 declaration 0x243c660
    // DWARF: ParentPtr(const GameCore::ParentPtr<GameCore::Unit::Instance> & rhs);
    ParentPtr(const ParentPtr<xp2::Type<"GameCore::Unit::Instance">> & rhs);
    // XP2 declaration 0x243c670
    ~ParentPtr();
    // XP2 declaration 0x265b650
    const GameCore::Unit::Instance * get() const;
    // XP2 declaration 0x28e1610
    // DWARF: GameCore::ParentPtr<GameCore::Unit::Instance> & operator=(const GameCore::ParentPtr<GameCore::Unit::Instance> & rhs);
    ParentPtr<xp2::Type<"GameCore::Unit::Instance">> & operator=(const ParentPtr<xp2::Type<"GameCore::Unit::Instance">> & rhs);
    // XP2 declaration 0x2c126d0
    ParentPtr();
    // XP2 declaration 0x2c126e0
    ParentPtr(GameCore::Unit::Instance * ptr);
    // XP2 declaration 0x2c12730
    // DWARF: bool operator!=(const GameCore::ParentPtr<GameCore::Unit::Instance> & a) const;
    bool operator!=(const ParentPtr<xp2::Type<"GameCore::Unit::Instance">> & a) const;
    // XP2 declaration 0x2c12740
    GameCore::Unit::Instance * operator->();
    // XP2 declaration 0x2c12750
    GameCore::Unit::Instance * edit();
    // XP2 declaration 0x2c12760
    const GameCore::Unit::Instance * operator->() const;
    // XP2 declaration 0x2c12770
    // DWARF: bool operator==(const GameCore::ParentPtr<GameCore::Unit::Instance> & a) const;
    bool operator==(const ParentPtr<xp2::Type<"GameCore::Unit::Instance">> & a) const;
    // XP2 declaration 0x2c443d0
    bool IsNULL() const;
private:
    GameCore::Unit::Instance * m_ptr;  // 0x0
};

} // namespace xp2::GameCore
