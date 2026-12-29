#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class PlotYields; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class CityPlotYields final : public GameEffects::Collections::SimpleCollection {
    GameEffects::PlotYields * m_PlotYields;
    GameCore::Player::ComponentID m_CityId;
    GameCore::Message::Handle m_OnPlotYieldsCollectionItemAddedEventHandle;
public:
    // XP2 declaration 0x233f7b0
    // XP2 declaration 0x233f810
    virtual ~CityPlotYields();
    // XP2 declaration 0x233f830
    static const char * GetTypeName();
    // XP2 declaration 0x233f840
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x233f850
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x233f940
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x233f8f0
    bool ObjectRelevant(const GameEffects::ModifierObjectReference & object) const;
};

} // namespace GameEffects::Collections
