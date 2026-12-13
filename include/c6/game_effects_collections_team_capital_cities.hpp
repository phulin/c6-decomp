#pragma once

#if 0 // XP2 scaffold
// GameEffects::Collections::TeamCapitalCities
namespace GameEffects::Collections {
class TeamCapitalCities : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2465b10
    TeamCapitalCities();
    // XP2 declaration 0x23425a0
    // XP2 declaration 0x2342610
    virtual ~TeamCapitalCities();  // virtual slot 0
    // XP2 declaration 0x2342630
    static const char * GetTypeName();
    // XP2 declaration 0x2342640
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2342650
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);  // virtual slot 12
private:
    // XP2 declaration 0x2342830
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);  // virtual slot 15
    // XP2 declaration 0x2342970
    void OnPlayerCapitalCityChanged();
    // XP2 declaration 0x2342980
    void OnPlayerRemovedFromGame();
    GameCore::Message::Handle m_PlayerCapitalCityChangedEventHandle;  // offset 0x58
    GameCore::Message::Handle m_PlayerRemovedFromGameEventHandle;  // offset 0x68
};
}
#endif // XP2 scaffold
