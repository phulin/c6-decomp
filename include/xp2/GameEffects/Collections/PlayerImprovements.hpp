#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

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
    xp2::Type<"GameCore::Message::Handle"> OnImprovementConstructedEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> OnImprovementPillagedEventHandle;  // 0x68
    xp2::Type<"GameCore::Message::Handle"> OnImprovementRepairedEventHandle;  // 0x78
    xp2::Type<"GameCore::Message::Handle"> OnImprovementDestroyedEventHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> OnTileAnnexedEventHandle;  // 0x98
};

} // namespace xp2::GameEffects::Collections
