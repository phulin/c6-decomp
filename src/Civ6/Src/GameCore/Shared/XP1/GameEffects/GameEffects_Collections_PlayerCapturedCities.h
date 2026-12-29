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

class PlayerCapturedCities final : public GameEffects::Collections::SimpleCollection {
    GameCore::PlayerTypes m_PlayerId;
    GameCore::Message::Handle m_OnCityConqueredEventHandle;
    GameCore::Message::Handle m_OnCityOccupiedEventHandle;
    GameCore::Message::Handle m_OnLastCityOccupiedEventHandle;
public:
    // XP2 declaration 0x239e6d0
    // XP2 declaration 0x239e770
    virtual ~PlayerCapturedCities();
    // XP2 declaration 0x239e790
    static const char * GetTypeName();
    // XP2 declaration 0x239e7a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x239e7b0
    virtual bool IsStreamingCollection() const;
protected:
    // XP2 declaration 0x239e7c0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x239e7d0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x239e9f0
    void OnCityConquered(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance * pCity);
    // XP2 declaration 0x239ea70
    void OnCityOccupied(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance * pCity);
};

} // namespace GameEffects::Collections

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
namespace GameEffects::Collections {
inline void PlayerCapturedCities::OnCityOccupied(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance* pCity) {
    const auto id = pCity->GetOwner();
    if (pCity && id == m_PlayerId && !GameCore::Context::Globals::GetPlayer(ePlayer).IsFreeCities())
        SimpleCollection::RemoveItem(MakeObject(pCity));
}
}
