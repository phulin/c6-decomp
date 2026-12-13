#pragma once

#if 0 // XP2 scaffold
// GameEffects::Collections::AllUnitDeaths
namespace GameEffects::Collections {
class AllUnitDeaths : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x245afe0
    AllUnitDeaths();
    // XP2 declaration 0x233f110
    // XP2 declaration 0x233f170
    virtual ~AllUnitDeaths();  // virtual slot 0
    // XP2 declaration 0x233f190
    static const char * GetTypeName();
    // XP2 declaration 0x233f1a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x233f1b0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);  // virtual slot 12
private:
    // XP2 declaration 0x233f290
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);  // virtual slot 15
    GameCore::Message::Handle m_OnCombat;  // offset 0x58
};
}
#endif // XP2 scaffold
