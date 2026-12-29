#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class MajorOpposingTeams final : public GameEffects::Collections::SimpleCollection {
    GameCore::TeamTypes m_eTeam;
    GameCore::Message::Handle m_OnPlayerAddedToGameEventHandle;
    GameCore::Message::Handle m_OnPlayerRemovedFromGameEventHandle;
    GameCore::Message::Handle m_OnPlayerRevivedEventHandle;
public:
    // XP2 declaration 0x2340060
    // XP2 declaration 0x2340100
    virtual ~MajorOpposingTeams();
    // XP2 declaration 0x2340120
    static const char * GetTypeName();
    // XP2 declaration 0x2340130
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2340160
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x2340280
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x2340480
    void OnPlayerRemovedFromOrAddedToGame(const GameCore::Player::Instance * player);
};

} // namespace GameEffects::Collections
