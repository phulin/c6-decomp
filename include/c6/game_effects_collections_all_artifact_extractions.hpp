#pragma once

#if 0 // XP2 scaffold
// GameEffects::Collections::AllArtifactExtractions
namespace GameEffects::Collections {
class AllArtifactExtractions : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2457270
    AllArtifactExtractions();
    // XP2 declaration 0x233dfc0
    // XP2 declaration 0x233e020
    virtual ~AllArtifactExtractions();  // virtual slot 0
    // XP2 declaration 0x233e040
    static const char * GetTypeName();
    // XP2 declaration 0x233e050
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x233e060
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);  // virtual slot 12
private:
    // XP2 declaration 0x233e070
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);  // virtual slot 15
    GameCore::Message::Handle m_OnExtraction;  // offset 0x58
};
}
#endif // XP2 scaffold
