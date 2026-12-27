#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/Collections/SimpleCollection.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"

namespace GameEffects::Collections {

class AllTeams final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnPlayerAddedToGameEventHandle;
    GameCore::Message::Handle m_OnPlayerRemovedFromGameEventHandle;
    GameCore::Message::Handle m_OnPlayerRevivedEventHandle;
public:
    // XP2 declaration 0x233ed60
    // XP2 declaration 0x233ee00
    virtual ~AllTeams();
    // XP2 declaration 0x233ee20
    static const char * GetTypeName();
    // XP2 declaration 0x233ee30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x233ee40
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x233ef60
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x233f100
    void OnPlayerRemovedFromOrAddedToGame();
};

} // namespace GameEffects::Collections
