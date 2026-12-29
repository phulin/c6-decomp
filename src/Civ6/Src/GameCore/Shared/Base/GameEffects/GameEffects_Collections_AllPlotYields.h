#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class PlotYields; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class AllPlotYields final : public GameEffects::Collections::SimpleCollection {
    GameEffects::PlotYields * m_PlotYields;
    GameCore::Message::Handle m_OnPlotYieldsCollectionItemAddedEventHandle;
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
};

} // namespace GameEffects::Collections
