#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class MajorOpposingTeams : public GameEffects::Collections::SimpleCollection {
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
public:
    // XP2 declaration 0x245dee0
    MajorOpposingTeams();
private:
    GameCore::TeamTypes m_eTeam;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerAddedToGameEventHandle;  // 0x60
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerRemovedFromGameEventHandle;  // 0x70
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerRevivedEventHandle;  // 0x80
};

} // namespace xp2::GameEffects::Collections
