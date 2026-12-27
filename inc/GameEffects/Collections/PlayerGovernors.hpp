#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/Collections/SimpleCollection.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"

namespace GameEffects::Collections {

class PlayerGovernors final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnGovernorCreatedEventHandle;
public:
    // XP2 declaration 0x239f770
    // XP2 declaration 0x239f7d0
    virtual ~PlayerGovernors();
    // XP2 declaration 0x239f7f0
    static const char * GetTypeName();
    // XP2 declaration 0x239f800
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x239f810
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x239f970
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
};

} // namespace GameEffects::Collections
