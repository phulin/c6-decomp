#pragma once

#if 0 // XP2 scaffold
// GameCore::ParentPtr<GameCore::Barbarian::Manager>
namespace GameCore {
class ParentPtr<GameCore::Barbarian::Manager> {
private:
    /* template argument T = GameCore::Barbarian::Manager */
    GameCore::Barbarian::Manager * m_ptr;  // offset 0x0
public:
    // XP2 declaration 0x263cd50
    ParentPtr();
    // XP2 declaration 0x263cd80
    ParentPtr(GameCore::Barbarian::Manager * ptr);
    // No separate body
    ParentPtr(const GameCore::ParentPtr<GameCore::Barbarian::Manager> &);
    // XP2 declaration 0x263cd70
    ~ParentPtr();
    // XP2 declaration 0x263cd90
    GameCore::ParentPtr<GameCore::Barbarian::Manager> & operator=(const GameCore::ParentPtr<GameCore::Barbarian::Manager> & rhs);
    // No separate body
    GameCore::Barbarian::Manager & operator*();
    // No separate body
    const GameCore::Barbarian::Manager & operator*() const;
    // XP2 declaration 0x263cdc0
    GameCore::Barbarian::Manager * operator->();
    // XP2 declaration 0x263cf70
    const GameCore::Barbarian::Manager * operator->() const;
    // No separate body
    bool IsNULL() const;
    // No separate body
    bool operator==(const GameCore::ParentPtr<GameCore::Barbarian::Manager> &) const;
    // No separate body
    bool operator!=(const GameCore::ParentPtr<GameCore::Barbarian::Manager> &) const;
    // No separate body
    const GameCore::Barbarian::Manager * get() const;
    // No separate body
    GameCore::Barbarian::Manager * edit();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::ParentPtr<GameCore::City::Instance>
namespace GameCore {
class ParentPtr<GameCore::City::Instance> {
private:
    /* template argument T = GameCore::City::Instance */
    GameCore::City::Instance * m_ptr;  // offset 0x0
public:
    // XP2 declaration 0x2868ff0
    ParentPtr();
    // XP2 declaration 0x285f040
    ParentPtr(GameCore::City::Instance * ptr);
    // XP2 declaration 0x20e2390
    ParentPtr(const GameCore::ParentPtr<GameCore::City::Instance> & rhs);
    // XP2 declaration 0x20e2450
    ~ParentPtr();
    // XP2 declaration 0x285f0f0
    GameCore::ParentPtr<GameCore::City::Instance> & operator=(const GameCore::ParentPtr<GameCore::City::Instance> & rhs);
    // XP2 declaration 0x2860a90
    GameCore::City::Instance & operator*();
    // XP2 declaration 0x271a430
    const GameCore::City::Instance & operator*() const;
    // XP2 declaration 0x285f5c0
    GameCore::City::Instance * operator->();
    // XP2 declaration 0x285fa50
    const GameCore::City::Instance * operator->() const;
    // XP2 declaration 0x2868fc0
    bool IsNULL() const;
    // No separate body
    bool operator==(const GameCore::ParentPtr<GameCore::City::Instance> &) const;
    // XP2 declaration 0x2882d00
    bool operator!=(const GameCore::ParentPtr<GameCore::City::Instance> & a) const;
    // XP2 declaration 0x285f0e0
    const GameCore::City::Instance * get() const;
    // XP2 declaration 0x285f630
    GameCore::City::Instance * edit();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::ParentPtr<GameCore::District::Instance>
namespace GameCore {
class ParentPtr<GameCore::District::Instance> {
private:
    /* template argument T = GameCore::District::Instance */
    GameCore::District::Instance * m_ptr;  // offset 0x0
public:
    // XP2 declaration 0x2921b10
    ParentPtr();
    // XP2 declaration 0x291cbc0
    ParentPtr(GameCore::District::Instance * ptr);
    // No separate body
    ParentPtr(const GameCore::ParentPtr<GameCore::District::Instance> &);
    // XP2 declaration 0x291cbe0
    ~ParentPtr();
    // XP2 declaration 0x291cbd0
    GameCore::ParentPtr<GameCore::District::Instance> & operator=(const GameCore::ParentPtr<GameCore::District::Instance> & rhs);
    // No separate body
    GameCore::District::Instance & operator*();
    // No separate body
    const GameCore::District::Instance & operator*() const;
    // XP2 declaration 0x291cbf0
    GameCore::District::Instance * operator->();
    // No separate body
    const GameCore::District::Instance * operator->() const;
    // No separate body
    bool IsNULL() const;
    // No separate body
    bool operator==(const GameCore::ParentPtr<GameCore::District::Instance> &) const;
    // No separate body
    bool operator!=(const GameCore::ParentPtr<GameCore::District::Instance> &) const;
    // No separate body
    const GameCore::District::Instance * get() const;
    // No separate body
    GameCore::District::Instance * edit();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::ParentPtr<GameCore::Player::Instance>
namespace GameCore {
class ParentPtr<GameCore::Player::Instance> {
private:
    /* template argument T = GameCore::Player::Instance */
    GameCore::Player::Instance * m_ptr;  // offset 0x0
public:
    // XP2 declaration 0x2058f80
    ParentPtr();
    // XP2 declaration 0x2035ba0
    ParentPtr(GameCore::Player::Instance * ptr);
    // XP2 declaration 0x29509c0
    ParentPtr(const GameCore::ParentPtr<GameCore::Player::Instance> & rhs);
    // XP2 declaration 0x2035bc0
    ~ParentPtr();
    // XP2 declaration 0x2035bb0
    GameCore::ParentPtr<GameCore::Player::Instance> & operator=(const GameCore::ParentPtr<GameCore::Player::Instance> & rhs);
    // XP2 declaration 0x2037b00
    GameCore::Player::Instance & operator*();
    // XP2 declaration 0x27cf380
    const GameCore::Player::Instance & operator*() const;
    // XP2 declaration 0x20377e0
    GameCore::Player::Instance * operator->();
    // XP2 declaration 0x20357b0
    const GameCore::Player::Instance * operator->() const;
    // XP2 declaration 0x2118d00
    bool IsNULL() const;
    // No separate body
    bool operator==(const GameCore::ParentPtr<GameCore::Player::Instance> &) const;
    // XP2 declaration 0x20377d0
    bool operator!=(const GameCore::ParentPtr<GameCore::Player::Instance> & a) const;
    // XP2 declaration 0x2037940
    const GameCore::Player::Instance * get() const;
    // XP2 declaration 0x20361d0
    GameCore::Player::Instance * edit();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::ParentPtr<GameCore::Unit::Instance>
namespace GameCore {
class ParentPtr<GameCore::Unit::Instance> {
private:
    /* template argument T = GameCore::Unit::Instance */
    GameCore::Unit::Instance * m_ptr;  // offset 0x0
public:
    // XP2 declaration 0x2c126d0
    ParentPtr();
    // XP2 declaration 0x2c126e0
    ParentPtr(GameCore::Unit::Instance * ptr);
    // XP2 declaration 0x243c660
    ParentPtr(const GameCore::ParentPtr<GameCore::Unit::Instance> & rhs);
    // XP2 declaration 0x243c670
    ~ParentPtr();
    // XP2 declaration 0x28e1610
    GameCore::ParentPtr<GameCore::Unit::Instance> & operator=(const GameCore::ParentPtr<GameCore::Unit::Instance> & rhs);
    // No separate body
    GameCore::Unit::Instance & operator*();
    // No separate body
    const GameCore::Unit::Instance & operator*() const;
    // XP2 declaration 0x2c12740
    GameCore::Unit::Instance * operator->();
    // XP2 declaration 0x2c12760
    const GameCore::Unit::Instance * operator->() const;
    // XP2 declaration 0x2c443d0
    bool IsNULL() const;
    // XP2 declaration 0x2c12770
    bool operator==(const GameCore::ParentPtr<GameCore::Unit::Instance> & a) const;
    // XP2 declaration 0x2c12730
    bool operator!=(const GameCore::ParentPtr<GameCore::Unit::Instance> & a) const;
    // XP2 declaration 0x265b650
    const GameCore::Unit::Instance * get() const;
    // XP2 declaration 0x2c12750
    GameCore::Unit::Instance * edit();
};
}
#endif // XP2 scaffold
