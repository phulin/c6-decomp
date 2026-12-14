#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Rules {

class Manager {
public:
    class Entry;
    // XP2 declaration 0x2bec250
    // XP2 declaration 0x2bec2a0
    virtual ~Manager();
    // XP2 declaration 0x2bec650
    static void Create();
    // XP2 declaration 0x2bec830
    Manager();
private:
    xp2::Type<"GameCore::Rules::Manager::Registry"> m_kRegistry;  // 0x8
};

class Manager::Entry {
public:
    // XP2 declaration 0x2bec7e0
    Entry();
    // XP2 declaration 0x2bec810
    ~Entry();
    // XP2 declaration 0x2becb40
    Entry(Manager::Entry &&);
private:
    GameCore::Rules::IInstance * m_pkRule;  // 0x0
    unsigned int m_uiID;  // 0x8
    String::BasicA m_szID;  // 0x10
    GameCore::Rules::CreateRuleFunc m_kCreator;  // 0x20
};

} // namespace xp2::GameCore::Rules
