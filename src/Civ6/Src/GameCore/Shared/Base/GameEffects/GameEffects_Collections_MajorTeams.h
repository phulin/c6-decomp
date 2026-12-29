#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class MajorTeams final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnPlayerAddedToGameEventHandle;
    GameCore::Message::Handle m_OnPlayerRemovedFromGameEventHandle;
    GameCore::Message::Handle m_OnPlayerRevivedEventHandle;
public:
    // XP2 declaration 0x2340850
    // XP2 declaration 0x23408f0
    virtual ~MajorTeams();
    // XP2 declaration 0x2340910
    static const char * GetTypeName();
    // XP2 declaration 0x2340920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2340930
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x2340a40
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x2340be0
    void OnPlayerRemovedFromOrAddedToGame(const GameCore::Player::Instance * player);
};

} // namespace GameEffects::Collections
