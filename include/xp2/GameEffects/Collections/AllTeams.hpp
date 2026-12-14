#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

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
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerAddedToGameEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerRemovedFromGameEventHandle;  // 0x68
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerRevivedEventHandle;  // 0x78
};

} // namespace xp2::GameEffects::Collections
