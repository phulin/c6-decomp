#pragma once

#if 0 // XP2 scaffold
// GameEffects::Collections::TeamCities
namespace GameEffects::Collections {
class TeamCities : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x25704c0
    TeamCities();
    // XP2 declaration 0x239fe30
    // XP2 declaration 0x239fea0
    virtual ~TeamCities();  // virtual slot 0
    // XP2 declaration 0x239fec0
    static const char * GetTypeName();
    // XP2 declaration 0x239fed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x239fee0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);  // virtual slot 12
private:
    // XP2 declaration 0x23a00e0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);  // virtual slot 15
    // XP2 declaration 0x23a0220
    void OnCityBuiltOrDestroyed();
    GameCore::Message::Handle m_OnCityBuilt;  // offset 0x58
    GameCore::Message::Handle m_OnCityDestroyed;  // offset 0x68
};
}
#endif // XP2 scaffold
