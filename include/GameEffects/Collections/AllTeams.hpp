#pragma once

#include "GameCore/Message/Handle.hpp"
#include "xp2/types.hpp"
#include "c6/modifiers/modifiers.hpp"

namespace GameEffects::Collections {

class AllTeams : public GameEffects::Collections::SimpleCollection {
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
public:
    // XP2 declaration 0x245a630
    AllTeams();
private:
    GameCore::Message::Handle m_OnPlayerAddedToGameEventHandle;  // 0x58
    GameCore::Message::Handle m_OnPlayerRemovedFromGameEventHandle;  // 0x68
    GameCore::Message::Handle m_OnPlayerRevivedEventHandle;  // 0x78
};

} // namespace GameEffects::Collections
