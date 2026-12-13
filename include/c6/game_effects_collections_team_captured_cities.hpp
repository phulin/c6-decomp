#pragma once

#if 0 // XP2 scaffold
// GameEffects::Collections::TeamCapturedCities
namespace GameEffects::Collections {
class TeamCapturedCities : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x24663e0
    TeamCapturedCities();
    // XP2 declaration 0x2342990
    // XP2 declaration 0x23429f0
    virtual ~TeamCapturedCities();  // virtual slot 0
    // XP2 declaration 0x2342a10
    static const char * GetTypeName();
    // XP2 declaration 0x2342a20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2342a30
    virtual bool IsStreamingCollection() const;  // virtual slot 1
protected:
    // XP2 declaration 0x2342b80
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);  // virtual slot 12
private:
    // XP2 declaration 0x2342a40
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);  // virtual slot 15
    // XP2 declaration 0x2342b00
    void OnCityConquered(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance * pCity);
    GameCore::TeamTypes m_TeamId;  // offset 0x58
    GameCore::Message::Handle m_OnCityConqueredEventHandle;  // offset 0x60
};
}
#endif // XP2 scaffold
