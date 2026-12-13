#pragma once

#if 0 // XP2 scaffold
// GameEffects::Collections::AllPlotYields
namespace GameEffects::Collections {
class AllPlotYields : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2459b80
    AllPlotYields();
    // XP2 declaration 0x233eba0
    // XP2 declaration 0x233ec00
    virtual ~AllPlotYields();  // virtual slot 0
    // XP2 declaration 0x233ec20
    static const char * GetTypeName();
    // XP2 declaration 0x233ec30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x233ec60
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);  // virtual slot 12
private:
    // XP2 declaration 0x233eca0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);  // virtual slot 15
    GameEffects::PlotYields * m_PlotYields;  // offset 0x58
    GameCore::Message::Handle m_OnPlotYieldsCollectionItemAddedEventHandle;  // offset 0x60
};
}
#endif // XP2 scaffold
