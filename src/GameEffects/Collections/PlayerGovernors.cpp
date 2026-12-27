#include "GameEffects/Collections/PlayerGovernors.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/GovernorSubType.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/PlayerGovernors.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239f800
void PlayerGovernors::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239f7f0
const char* PlayerGovernors::GetTypeName() { return "COLLECTION_PLAYER_GOVERNORS"; }

// Linux XP2 RVA 0x239f770
// Linux XP2 RVA 0x239f7d0
PlayerGovernors::~PlayerGovernors() {
    m_OnGovernorCreatedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239f810
bool PlayerGovernors::GetItems(ModifierObjectReferenceList& items) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner) return true;
    const auto* player = owner->GetPlayer();
    const auto& governors = GameCore::Player::Governors::Get(player).GetGovernors();
    for (auto governor = governors.Begin(); governor != governors.End(); governor++)
        items.emplace_back(MakeObject(&*governor, GovernorSubType::Base, 0));
    return true;
}

// Linux XP2 RVA 0x239f970
bool PlayerGovernors::OnInitialize(const CollectionParameters& parameters) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner) return false;
    const auto id = owner->GetPlayerId();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGovernorCreatedEventHandle = signals.OnGovernorAppointed.Subscribe(
        // Linux XP2 RVA 0x240e580
        [this, id](const GameCore::Governor::Instance* governor) {
            if (governor->GetOwner() == id)
                SimpleCollection::AddItem(MakeObject(governor, GovernorSubType::Base, 0));
        });
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/PlayerGovernors.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors>> autoregPlayerGovernors;
}
