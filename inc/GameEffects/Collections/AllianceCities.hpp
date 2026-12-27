#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/Collections/SimpleCollection.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"

namespace GameEffects::Collections {

class AllianceCities final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnCityBuiltEventHandle;
    GameCore::Message::Handle m_OnCityDestroyedEventHandle;
public:
    // XP2 declaration 0x2399200
    // XP2 declaration 0x2399270
    virtual ~AllianceCities();
    // XP2 declaration 0x2399290
    static const char * GetTypeName();
    // XP2 declaration 0x23992a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x23992b0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x2399570
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x23996b0
    void OnCityBuildOrDestroyed(GameCore::City::Instance * city);
};

} // namespace GameEffects::Collections
