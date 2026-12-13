#pragma once

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerImprovements
namespace GameEffects::Collections {
class PlayerImprovements : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2463180
    PlayerImprovements();
    // XP2 declaration 0x2341790
    // XP2 declaration 0x2341880
    virtual ~PlayerImprovements();  // virtual slot 0
    // XP2 declaration 0x23418a0
    static const char * GetTypeName();
    // XP2 declaration 0x23418b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x23418c0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);  // virtual slot 12
private:
    // XP2 declaration 0x2341a30
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);  // virtual slot 15
    GameCore::Message::Handle OnImprovementConstructedEventHandle;  // offset 0x58
    GameCore::Message::Handle OnImprovementPillagedEventHandle;  // offset 0x68
    GameCore::Message::Handle OnImprovementRepairedEventHandle;  // offset 0x78
    GameCore::Message::Handle OnImprovementDestroyedEventHandle;  // offset 0x88
    GameCore::Message::Handle OnTileAnnexedEventHandle;  // offset 0x98
};
}
#endif // XP2 scaffold
