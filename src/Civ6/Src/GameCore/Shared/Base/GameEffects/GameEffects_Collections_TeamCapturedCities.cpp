#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_TeamCapturedCities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Collections/TeamCapturedCities.cpp.h"
#include <functional>

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2342a30
bool TeamCapturedCities::IsStreamingCollection() const {
    return true;
}

// Linux XP2 RVA 0x2342a10
const char* TeamCapturedCities::GetTypeName() { return "COLLECTION_TEAM_CAPTURED_CITIES"; }

// Linux XP2 RVA 0x2342a20
void TeamCapturedCities::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x2342990
// Linux XP2 RVA 0x23429f0
TeamCapturedCities::~TeamCapturedCities() {
    m_OnCityConqueredEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2342b80
bool TeamCapturedCities::GetItems(ModifierObjectReferenceList& items) {
    return false;
}

// Linux XP2 RVA 0x2342a40
bool TeamCapturedCities::OnInitialize(const CollectionParameters& parameters) {
    // XP2 subscribes without assigning m_TeamId here.
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityConqueredEventHandle = signals.OnCityConquered.Subscribe(
        std::bind(&TeamCapturedCities::OnCityConquered, this, std::placeholders::_1, std::placeholders::_2));
    return true;
}

// Linux XP2 RVA 0x2342b00
void TeamCapturedCities::OnCityConquered(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance* pCity) {
    auto& players = GameCore::Context::Globals::GetPlayerManager();
    const auto* player = players.GetValidPlayer(pCity->GetOwner());
    if (player && player->GetTeam() == m_TeamId) SimpleCollection::AddItem(MakeObject(pCity));
}

} // namespace GameEffects::Collections

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.parts/CollectionFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities>> autoregTeamCapturedCities;
}
