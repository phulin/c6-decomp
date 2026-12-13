#pragma once

#if 0 // XP2 scaffold
// GameEffects::Collections::TeamDistricts
namespace GameEffects::Collections {
class TeamDistricts : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2570d90
    TeamDistricts();
    // XP2 declaration 0x23a0230
    // XP2 declaration 0x23a02a0
    virtual ~TeamDistricts();  // virtual slot 0
    // XP2 declaration 0x23a02c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a02d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x23a02e0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);  // virtual slot 12
private:
    // XP2 declaration 0x23a04f0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);  // virtual slot 15
    // XP2 declaration 0x23a0630
    void OnDistrictConstructedOrDestroyed();
    GameCore::Message::Handle m_OnDistrictConstructed;  // offset 0x58
    GameCore::Message::Handle m_OnDistrictDestroyed;  // offset 0x68
};
}
#endif // XP2 scaffold
