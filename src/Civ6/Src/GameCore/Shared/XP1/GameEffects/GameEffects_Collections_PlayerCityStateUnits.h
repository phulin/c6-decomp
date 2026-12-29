#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class PlayerCityStateUnits final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnUnitCreatedEventHandle;
    GameCore::Message::Handle m_OnUnitDestroyedEventHandle;
    GameCore::Message::Handle m_OnInfluenceTokenEventHandle;
    GameCore::Message::Handle m_OnPlayerMurderedEventHandle;
    GameCore::Message::Handle m_OnPlayerRevivedEventHandle;
public:
    // XP2 declaration 0x239ee40
    // XP2 declaration 0x239ef30
    virtual ~PlayerCityStateUnits();
    // XP2 declaration 0x239ef50
    static const char * GetTypeName();
    // XP2 declaration 0x239ef60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x239ef70
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x239f120
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
};

} // namespace GameEffects::Collections
