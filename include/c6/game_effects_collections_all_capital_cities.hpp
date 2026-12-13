#pragma once

#if 0 // XP2 scaffold
// GameEffects::Collections::AllCapitalCities
namespace GameEffects::Collections {
class AllCapitalCities : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2457d30
    AllCapitalCities();
    // XP2 declaration 0x233e1b0
    static const char * GetTypeName();
    // XP2 declaration 0x233e1c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x233e120
    // XP2 declaration 0x233e190
    virtual ~AllCapitalCities();  // virtual slot 0
protected:
    // XP2 declaration 0x233e1d0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);  // virtual slot 12
private:
    // XP2 declaration 0x233e400
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);  // virtual slot 15
    // XP2 declaration 0x233e540
    void OnPlayerCapitalCityChanged();
    // XP2 declaration 0x233e550
    void OnPlayerRemovedFromGame();
    GameCore::Message::Handle m_PlayerCapitalCityChangedEventHandle;  // offset 0x58
    GameCore::Message::Handle m_PlayerRemovedFromGameEventHandle;  // offset 0x68
};
}
#endif // XP2 scaffold
