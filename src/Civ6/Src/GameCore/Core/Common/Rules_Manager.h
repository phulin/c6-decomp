#pragma once

#include <functional>
#include <memory>
#include <vector>

namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules {

using CreateRuleFunc = std::function<GameCore::Rules::IInstance *()>;

} // namespace GameCore::Rules

namespace GameCore::Rules { class IInstance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Rules {

class Manager {
    struct Entry;
    using Registry = std::vector<GameCore::Rules::Manager::Entry, std::allocator<GameCore::Rules::Manager::Entry> >;
    struct Entry {
        GameCore::Rules::IInstance * m_pkRule;
        uint m_uiID;
        ::String::BasicA m_szID;
        GameCore::Rules::CreateRuleFunc m_kCreator;
        // XP2 declaration 0x2bec7e0
        Entry();
    };
protected:
    GameCore::Rules::Manager::Registry m_kRegistry;
public:
    // XP2 declaration 0x2bec250
    // XP2 declaration 0x2bec2a0
    virtual ~Manager();
    // XP2 declaration 0x2bec2c0
    virtual void Initialize();
    // XP2 declaration 0x2bec370
    virtual void InitializePostLoad();
    // XP2 declaration 0x2bec2e0
    virtual void Uninitialize();
    // XP2 declaration 0x2bec560
    virtual void Register(const char * pszRuleName, GameCore::Rules::CreateRuleFunc kFunc);
    // XP2 declaration 0x2bec430
    virtual GameCore::Rules::IInstance * GetRules(uint uiID);
    // XP2 declaration 0x2bec460
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2bec510
    virtual void Write(::Serialization::OStream & stream);
    // XP2 declaration 0x2bec650
    static void Create();
    // XP2 declaration 0x2bec6a0
    static GameCore::Rules::Manager & Get();
    // XP2 declaration 0x2bec6b0
    static void Set(GameCore::Rules::Manager * pkInstance);
protected:
    // XP2 declaration 0x2bec2f0
    virtual void CreateRules();
    // XP2 declaration 0x2bec330
    virtual void InitializeRules();
    // XP2 declaration 0x2bec3b0
    virtual void UninitializeRules();
};

} // namespace GameCore::Rules

namespace GameCore::Rules {

// Linux XP2 RVA 0x2bec7e0
inline Manager::Entry::Entry() : m_pkRule(nullptr), m_uiID(0) {}

} // namespace GameCore::Rules
