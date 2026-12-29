#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class EmergencyPlayers final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnPlayerAddedToGameEventHandle;
    GameCore::Message::Handle m_OnPlayerRemovedFromGameEventHandle;
public:
    // XP2 declaration 0x239cbc0
    // XP2 declaration 0x239cc30
    virtual ~EmergencyPlayers();
    // XP2 declaration 0x239cc50
    static const char * GetTypeName();
    // XP2 declaration 0x239cc60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x239cc70
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x239ce00
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x239cf10
    void OnPlayerRemovedFromOrAddedToGame(GameCore::Player::Instance * player);
};

} // namespace GameEffects::Collections
