#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class EmergencyCities final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnCityBuiltEventHandle;
    GameCore::Message::Handle m_OnCityDestroyedEventHandle;
public:
    // XP2 declaration 0x239bc40
    // XP2 declaration 0x239bcb0
    virtual ~EmergencyCities();
    // XP2 declaration 0x239bcd0
    static const char * GetTypeName();
    // XP2 declaration 0x239bce0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x239bcf0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x239bfb0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x239c160
    bool ObjectRelevant(GameCore::City::Instance * city);
    // XP2 declaration 0x239c0f0
    void OnCityBuilt(GameCore::City::Instance * city);
    // XP2 declaration 0x239c1d0
    void OnCityDestroyed(GameCore::City::Instance * city);
};

} // namespace GameEffects::Collections
