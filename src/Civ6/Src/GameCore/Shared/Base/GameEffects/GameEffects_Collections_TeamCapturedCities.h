#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class TeamCapturedCities final : public GameEffects::Collections::SimpleCollection {
    GameCore::TeamTypes m_TeamId;
    GameCore::Message::Handle m_OnCityConqueredEventHandle;
public:
    // XP2 declaration 0x2342990
    // XP2 declaration 0x23429f0
    virtual ~TeamCapturedCities();
    // XP2 declaration 0x2342a10
    static const char * GetTypeName();
    // XP2 declaration 0x2342a20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2342a30
    virtual bool IsStreamingCollection() const;
protected:
    // XP2 declaration 0x2342b80
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x2342a40
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x2342b00
    void OnCityConquered(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance * pCity);
};

} // namespace GameEffects::Collections
