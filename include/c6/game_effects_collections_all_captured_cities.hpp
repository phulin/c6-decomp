#pragma once

#if 0 // XP2 scaffold
// GameEffects::Collections::AllCapturedCities
namespace GameEffects::Collections {
class AllCapturedCities : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x24588e0
    AllCapturedCities();
    // XP2 declaration 0x233e560
    // XP2 declaration 0x233e5c0
    virtual ~AllCapturedCities();  // virtual slot 0
    // XP2 declaration 0x233e5e0
    static const char * GetTypeName();
    // XP2 declaration 0x233e5f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x233e600
    virtual bool IsStreamingCollection() const;  // virtual slot 1
protected:
    // XP2 declaration 0x233e610
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);  // virtual slot 12
private:
    // XP2 declaration 0x233e620
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);  // virtual slot 15
    // XP2 declaration 0x233e6e0
    void OnCityConquered(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance * pCity);
    GameCore::Message::Handle m_OnCityConqueredEventHandle;  // offset 0x58
};
}
#endif // XP2 scaffold
