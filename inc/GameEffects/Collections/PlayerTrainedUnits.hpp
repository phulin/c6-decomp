#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/Collections/SimpleCollection.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"

namespace GameEffects::Collections {

class PlayerTrainedUnits final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnUnitInitializedEventHandle;
public:
    // XP2 declaration 0x239fa40
    // XP2 declaration 0x239faa0
    virtual ~PlayerTrainedUnits();
    // XP2 declaration 0x239fac0
    static const char * GetTypeName();
    // XP2 declaration 0x239fad0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x239fae0
    virtual bool IsStreamingCollection() const;
protected:
    // XP2 declaration 0x239faf0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x239fb00
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
};

} // namespace GameEffects::Collections
