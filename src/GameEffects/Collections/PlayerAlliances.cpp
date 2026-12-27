#include "GameEffects/Collections/PlayerAlliances.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/PlayerAlliances.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239e170
void PlayerAlliances::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239e160
const char* PlayerAlliances::GetTypeName() { return "COLLECTION_PLAYER_ALLIANCES"; }

// Linux XP2 RVA 0x239e0d0
// Linux XP2 RVA 0x239e140
PlayerAlliances::~PlayerAlliances() {
    OnAllianceDeclaredHandle.Unsubscribe();
    OnAllianceEndedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239e180
bool PlayerAlliances::GetItems(ModifierObjectReferenceList& items) {
    GameCore::Context::Globals::GetMap();
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner || !owner->GetPlayer()) return false;
    for (const auto* other : GameCore::Context::Globals::GetPlayerManager().GetAliveMajors()) {
        if (!other || !GameCore::Game::DiplomaticRelations::Get().IsAllied(owner->GetPlayerId(), other->GetID()))
            continue;
        const auto* player = owner->GetPlayer();
        auto type = GameCore::Game::DiplomaticRelations::Get().GetAllianceType(owner->GetPlayerId(), other->GetID());
        items.emplace_back(MakeObject(MakeAllianceReference(player, other, type)));
    }
    return true;
}

// Linux XP2 RVA 0x239e370
bool PlayerAlliances::OnInitialize(const CollectionParameters& parameters) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner) return false;
    const auto id = owner->GetPlayerId();
    auto& signals = parameters.GameEffects.GetSignals();
    OnAllianceDeclaredHandle = signals.OnAllianceDeclared.Subscribe(
        // Linux XP2 RVA 0x240d680
        [this, id](const GameCore::Player::Instance* first, const GameCore::Player::Instance* second,
                   GameCore::AllianceTypes type) {
            if (((first && first->GetID() == id) || (second && second->GetID() == id)) &&
                type != GameCore::AllianceTypes::NO_ALLIANCE)
                SimpleCollection::AddItem(MakeObject(MakeAllianceReference(first, second, type)));
        });
    OnAllianceEndedHandle = signals.OnAllianceEnded.Subscribe(
        // Linux XP2 RVA 0x240d800
        [this, id](const GameCore::Player::Instance* first, const GameCore::Player::Instance* second,
                   GameCore::AllianceTypes type) {
            if ((first && first->GetID() == id) || (second && second->GetID() == id))
                SimpleCollection::RemoveItem(MakeObject(MakeAllianceReference(first, second, type)));
        });
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/PlayerAlliances.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances>> autoregPlayerAlliances;
}
