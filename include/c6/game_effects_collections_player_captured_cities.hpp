#pragma once

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerCapturedCities
namespace GameEffects::Collections {
class PlayerCapturedCities : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x256c2d0
    PlayerCapturedCities();
    // XP2 declaration 0x239e6d0
    // XP2 declaration 0x239e770
    virtual ~PlayerCapturedCities();  // virtual slot 0
    // XP2 declaration 0x239e790
    static const char * GetTypeName();
    // XP2 declaration 0x239e7a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x239e7b0
    virtual bool IsStreamingCollection() const;  // virtual slot 1
protected:
    // XP2 declaration 0x239e7c0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);  // virtual slot 12
private:
    // XP2 declaration 0x239e7d0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);  // virtual slot 15
    // XP2 declaration 0x239e9f0
    void OnCityConquered(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance * pCity);
    // XP2 declaration 0x239ea70
    void OnCityOccupied(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance * pCity);
    GameCore::PlayerTypes m_PlayerId;  // offset 0x58
    GameCore::Message::Handle m_OnCityConqueredEventHandle;  // offset 0x60
    GameCore::Message::Handle m_OnCityOccupiedEventHandle;  // offset 0x70
    GameCore::Message::Handle m_OnLastCityOccupiedEventHandle;  // offset 0x80
};
}
#endif // XP2 scaffold
