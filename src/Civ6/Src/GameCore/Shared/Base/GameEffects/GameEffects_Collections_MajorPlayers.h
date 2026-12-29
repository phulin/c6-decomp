#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class MajorPlayers final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnPlayerAddedToGameEventHandle;
    GameCore::Message::Handle m_OnPlayerRemovedFromGameEventHandle;
    GameCore::Message::Handle m_OnPlayerRevivedEventHandle;
public:
    // XP2 declaration 0x23404c0
    // XP2 declaration 0x2340560
    virtual ~MajorPlayers();
    // XP2 declaration 0x2340580
    static const char * GetTypeName();
    // XP2 declaration 0x2340590
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x23405a0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x2340690
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
};

} // namespace GameEffects::Collections
