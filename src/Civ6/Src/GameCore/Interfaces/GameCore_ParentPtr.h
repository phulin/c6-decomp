#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore {

template<class T>
class ParentPtr {
    T * m_ptr;
public:
    // XP2 declaration 0x2058f80
    // XP2 declaration 0x263cd50
    // XP2 declaration 0x2868ff0
    // XP2 declaration 0x2921b10
    // XP2 declaration 0x2c126d0
    ParentPtr();
    // XP2 declaration 0x2035ba0
    // XP2 declaration 0x263cd80
    // XP2 declaration 0x285f040
    // XP2 declaration 0x291cbc0
    // XP2 declaration 0x2c126e0
    ParentPtr(T * ptr);
    // XP2 declaration 0x20e2390
    // XP2 declaration 0x243c660
    // XP2 declaration 0x29509c0
    ParentPtr(const ParentPtr & rhs);
    // XP2 declaration 0x2035bc0
    // XP2 declaration 0x20e2450
    // XP2 declaration 0x243c670
    // XP2 declaration 0x263cd70
    // XP2 declaration 0x291cbe0
    ~ParentPtr();
    // XP2 declaration 0x2035bb0
    // XP2 declaration 0x263cd90
    // XP2 declaration 0x285f0f0
    // XP2 declaration 0x28e1610
    // XP2 declaration 0x291cbd0
    ParentPtr & operator=(const ParentPtr & rhs);
    // XP2 declaration 0x2037b00
    // XP2 declaration 0x2860a90
    T & operator*();
    // XP2 declaration 0x271a430
    // XP2 declaration 0x27cf380
    const T & operator*() const;
    // XP2 declaration 0x20377e0
    // XP2 declaration 0x263cdc0
    // XP2 declaration 0x285f5c0
    // XP2 declaration 0x291cbf0
    // XP2 declaration 0x2c12740
    T * operator->();
    // XP2 declaration 0x20357b0
    // XP2 declaration 0x263cf70
    // XP2 declaration 0x285fa50
    // XP2 declaration 0x2c12760
    const T * operator->() const;
    // XP2 declaration 0x2118d00
    // XP2 declaration 0x2868fc0
    // XP2 declaration 0x2c443d0
    bool IsNULL() const;
    // XP2 declaration 0x2c12770
    bool operator==(const ParentPtr & a) const;
    // XP2 declaration 0x20377d0
    // XP2 declaration 0x2882d00
    // XP2 declaration 0x2c12730
    bool operator!=(const ParentPtr & a) const;
    // XP2 declaration 0x2037940
    // XP2 declaration 0x265b650
    // XP2 declaration 0x285f0e0
    const T * get() const;
    // XP2 declaration 0x20361d0
    // XP2 declaration 0x285f630
    // XP2 declaration 0x2c12750
    T * edit();
};

} // namespace GameCore
