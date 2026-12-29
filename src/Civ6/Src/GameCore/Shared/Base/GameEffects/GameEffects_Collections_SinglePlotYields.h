#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class PlotYields; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Collections {

class SinglePlotYields final : public GameEffects::Collections::SimpleCollection {
    GameEffects::PlotYields * m_PlotYields;
    GameEffects::PlotIndex m_PlotIndex;
    GameCore::Message::Handle m_OnPlotYieldsCollectionItemAddedEventHandle;
public:
    // XP2 declaration 0x2342310
    // XP2 declaration 0x2342370
    virtual ~SinglePlotYields();
    // XP2 declaration 0x2342390
    static const char * GetTypeName();
    // XP2 declaration 0x23423a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x23423b0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x2342480
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x2342450
    bool ObjectRelevant(const GameEffects::ModifierObjectReference & object) const;
};

} // namespace GameEffects::Collections
