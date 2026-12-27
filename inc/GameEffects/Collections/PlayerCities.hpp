#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/Collections/SimpleCollection.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"

namespace GameEffects::Collections {

class PlayerCities final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnCityBuiltEventHandle;
    GameCore::Message::Handle m_OnCityDestroyedEventHandle;
public:
    // XP2 declaration 0x239eaf0
    // XP2 declaration 0x239eb60
    virtual ~PlayerCities();
    // XP2 declaration 0x239eb80
    static const char * GetTypeName();
    // XP2 declaration 0x239eb90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x239eba0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x239ece0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
};

} // namespace GameEffects::Collections
