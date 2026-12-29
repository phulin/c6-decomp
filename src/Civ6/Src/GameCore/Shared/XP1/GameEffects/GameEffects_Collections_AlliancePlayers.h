#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class AlliancePlayers final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnPlayerAddedToGameEventHandle;
    GameCore::Message::Handle m_OnPlayerRemovedFromGameEventHandle;
public:
    // XP2 declaration 0x2399eb0
    // XP2 declaration 0x2399f20
    virtual ~AlliancePlayers();
    // XP2 declaration 0x2399f40
    static const char * GetTypeName();
    // XP2 declaration 0x2399f50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2399f60
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x239a0a0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x239a1b0
    void OnPlayerRemovedFromOrAddedToGame(GameCore::Player::Instance * player);
};

} // namespace GameEffects::Collections
