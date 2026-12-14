#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class AllArtifactExtractions : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x233dfc0
    // XP2 declaration 0x233e020
    virtual ~AllArtifactExtractions();
    // XP2 declaration 0x233e040
    static const char * GetTypeName();
    // XP2 declaration 0x233e050
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x233e060
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x233e070
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
public:
    // XP2 declaration 0x2457270
    AllArtifactExtractions();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnExtraction;  // 0x58
};

} // namespace xp2::GameEffects::Collections
