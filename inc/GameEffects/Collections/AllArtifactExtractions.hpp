#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/Collections/SimpleCollection.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"

namespace GameEffects::Collections {

class AllArtifactExtractions final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnExtraction;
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
};

} // namespace GameEffects::Collections
