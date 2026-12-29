#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class PlotYields; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class PlayerPlotYields final : public GameEffects::Collections::SimpleCollection {
    GameEffects::PlotYields * m_PlotYields;
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Message::Handle m_OnPlotYieldsCollectionItemAddedEventHandle;
public:
    // XP2 declaration 0x2341d50
    // XP2 declaration 0x2341db0
    virtual ~PlayerPlotYields();
    // XP2 declaration 0x2341dd0
    static const char * GetTypeName();
    // XP2 declaration 0x2341de0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2341df0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x2341ec0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x2341e90
    bool ObjectRelevant(const GameEffects::ModifierObjectReference & object) const;
};

} // namespace GameEffects::Collections
