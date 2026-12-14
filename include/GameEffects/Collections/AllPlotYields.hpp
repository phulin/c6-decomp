#pragma once

#include "GameCore/Message/Handle.hpp"
#include "xp2/types.hpp"
#include "c6/modifiers/modifiers.hpp"

namespace GameEffects::Collections {

class AllPlotYields : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x233eba0
    // XP2 declaration 0x233ec00
    virtual ~AllPlotYields();
    // XP2 declaration 0x233ec20
    static const char * GetTypeName();
    // XP2 declaration 0x233ec30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x233ec60
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x233eca0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
public:
    // XP2 declaration 0x2459b80
    AllPlotYields();
private:
    GameEffects::PlotYields * m_PlotYields;  // 0x58
    GameCore::Message::Handle m_OnPlotYieldsCollectionItemAddedEventHandle;  // 0x60
};

} // namespace GameEffects::Collections
