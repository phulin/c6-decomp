#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Collections/SimpleCollection.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"

namespace GameEffects::Collections {

class OwnerCity final : public GameEffects::Collections::SimpleCollection {
    GameEffects::ModifierObjectReference m_Object;
public:
    // XP2 declaration 0x2340c00
    static const char * GetTypeName();
    // XP2 declaration 0x2340c10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2340c30
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x2340c90
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
};

} // namespace GameEffects::Collections
