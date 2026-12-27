#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/Collections/SimpleCollection.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"

namespace GameEffects::Collections {

class CityDistricts final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnDistrictBuiltEventHandle;
    GameCore::Message::Handle m_OnDistrictDestroyedEventHandle;
public:
    // XP2 declaration 0x239b280
    // XP2 declaration 0x239b2f0
    virtual ~CityDistricts();
    // XP2 declaration 0x239b310
    static const char * GetTypeName();
    // XP2 declaration 0x239b320
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x239b330
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x239b4a0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
};

} // namespace GameEffects::Collections
