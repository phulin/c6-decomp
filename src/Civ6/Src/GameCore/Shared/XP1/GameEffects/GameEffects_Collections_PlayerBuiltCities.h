#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class PlayerBuiltCities final : public GameEffects::Collections::SimpleCollection {
    GameCore::PlayerTypes m_OwningPlayer;
    GameCore::Message::Handle m_OnCityCreatedEventHandle;
public:
    // XP2 declaration 0x239e4d0
    // XP2 declaration 0x239e530
    virtual ~PlayerBuiltCities();
    // XP2 declaration 0x239e550
    static const char * GetTypeName();
    // XP2 declaration 0x239e560
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x239e570
    virtual bool IsStreamingCollection() const;
protected:
    // XP2 declaration 0x239e580
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x239e590
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x239e670
    void OnCityCreated(GameCore::City::Instance * builtCity, bool bCopiedCity);
};

} // namespace GameEffects::Collections
