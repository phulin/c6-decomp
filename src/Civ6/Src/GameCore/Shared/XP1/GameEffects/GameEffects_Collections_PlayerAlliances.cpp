#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_PlayerAlliances.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239e0d0
// Linux XP2 RVA 0x239e140
PlayerAlliances::~PlayerAlliances() {
    OnAllianceDeclaredHandle.Unsubscribe();
    OnAllianceEndedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239e160
const char* PlayerAlliances::GetTypeName() { return "COLLECTION_PLAYER_ALLIANCES"; }

// Linux XP2 RVA 0x239e170
void PlayerAlliances::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239e180
bool PlayerAlliances::GetItems(ModifierObjectReferenceList& items) {
    const auto* pkMap = GameCore::Context::Globals::GetMap();

    auto* playerInterface = GetOwner()->QueryInterface<IPlayerInterface>();
    if (playerInterface && playerInterface->GetPlayer()) {
        for (auto* pOtherPlayer : GameCore::Context::Globals::GetPlayerManager().GetAliveMajors()) {
            if (pOtherPlayer &&
                GameCore::Game::DiplomaticRelations::Get().IsAllied(playerInterface->GetPlayerId(), pOtherPlayer->GetID())) {
                items.emplace_back(MakeObject(MakeAllianceReference(playerInterface->GetPlayer(), pOtherPlayer,
                    GameCore::Game::DiplomaticRelations::Get().GetAllianceType(playerInterface->GetPlayerId(), pOtherPlayer->GetID()))));
            }
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x239e370
bool PlayerAlliances::OnInitialize(const CollectionParameters& parameters) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner) return false;
    const auto id = owner->GetPlayerId();
    const auto added =
        // Linux XP2 RVA 0x240d680
        [this, id](const GameCore::Player::Instance* first, const GameCore::Player::Instance* second,
                   GameCore::AllianceTypes type) {
            if (((first && first->GetID() == id) || (second && second->GetID() == id)) &&
                type != GameCore::AllianceTypes::NO_ALLIANCE)
                SimpleCollection::AddItem(MakeObject(MakeAllianceReference(first, second, type)));
        };
    const auto removed =
        // Linux XP2 RVA 0x240d800
        [this, id](const GameCore::Player::Instance* first, const GameCore::Player::Instance* second,
                   GameCore::AllianceTypes type) {
            if ((first && first->GetID() == id) || (second && second->GetID() == id))
                SimpleCollection::RemoveItem(MakeObject(MakeAllianceReference(first, second, type)));
        };
    auto& signals = parameters.GameEffects.GetSignals();
    OnAllianceDeclaredHandle = signals.OnAllianceDeclared.Subscribe(added);
    OnAllianceEndedHandle = signals.OnAllianceEnded.Subscribe(removed);
    return true;
}

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances>> autoregPlayerAlliances;

} // namespace
