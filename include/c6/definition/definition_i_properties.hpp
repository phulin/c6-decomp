#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::IProperties
namespace GameCore::Definition {
class IProperties {
public:
    // XP2 declaration 0x26411d0
    IProperties();
    // XP2 declaration 0x26411f0
    // XP2 declaration 0x2641210
    virtual ~IProperties();  // virtual slot 0
    // XP2 declaration 0x2641230  stock definition
    const GameCore::Definition::Property & GetProperty(uint hID) const;
    // XP2 declaration 0x2641250  stock definition
    const GameCore::Definition::Property * FindProperty(uint hID) const;
protected:
    // XP2 declaration 0x2641270
    void _ResolveProperties(Database::IDatabaseQuery1 * pQuery, const char * szKeyName);
    GameCore::Definition::PropertyMap * m_pkProperties;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PropertyManagerAccessor
namespace GameCore::Definition {
class PropertyManagerAccessor {
public:
    // XP2 declaration 0x2641510
    PropertyManagerAccessor();
    // XP2 declaration 0x2641140
    ~PropertyManagerAccessor();
    // XP2 declaration 0x2641150
    GameCore::Definition::PropertyManager * Get();
protected:
    GameCore::Definition::PropertyManager * m_pkPropertyManager;  // offset 0x0
};
}
#endif // XP2 scaffold
