#pragma once

#include "GameCore/Message/Handle.hpp"
#include "xp2/types.hpp"
#include "c6/modifiers/modifiers.hpp"

namespace GameEffects::Collections {

class PlayerImprovements : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2341790
    // XP2 declaration 0x2341880
    virtual ~PlayerImprovements();
    // XP2 declaration 0x23418a0
    static const char * GetTypeName();
    // XP2 declaration 0x23418b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x23418c0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x2341a30
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
public:
    // XP2 declaration 0x2463180
    PlayerImprovements();
private:
    GameCore::Message::Handle OnImprovementConstructedEventHandle;  // 0x58
    GameCore::Message::Handle OnImprovementPillagedEventHandle;  // 0x68
    GameCore::Message::Handle OnImprovementRepairedEventHandle;  // 0x78
    GameCore::Message::Handle OnImprovementDestroyedEventHandle;  // 0x88
    GameCore::Message::Handle OnTileAnnexedEventHandle;  // 0x98
};

} // namespace GameEffects::Collections
