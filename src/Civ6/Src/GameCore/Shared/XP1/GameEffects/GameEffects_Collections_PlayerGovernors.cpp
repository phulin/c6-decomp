#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_PlayerGovernors.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239f770
// Linux XP2 RVA 0x239f7d0
PlayerGovernors::~PlayerGovernors() {
    m_OnGovernorCreatedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239f7f0
const char* PlayerGovernors::GetTypeName() { return "COLLECTION_PLAYER_GOVERNORS"; }

// Linux XP2 RVA 0x239f800
void PlayerGovernors::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239f810
bool PlayerGovernors::GetItems(ModifierObjectReferenceList& items) {
    auto* playerInterface = GetOwner()->QueryInterface<IPlayerInterface>();
    if (playerInterface) {
        const auto* player = playerInterface->GetPlayer();
        const auto& kPlayerGovernors = GameCore::Player::Governors::Get(player);
        const auto& governors = kPlayerGovernors.GetGovernors();

        for (auto it = governors.Begin(); it != governors.End(); it++) {
            const auto* pkGovernor = &*it;
            items.emplace_back(MakeObject(pkGovernor, GovernorSubType::Base, 0));
        }
    }
    return true;
}

// Linux XP2 RVA 0x239f970
bool PlayerGovernors::OnInitialize(const CollectionParameters& parameters) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner) return false;
    const auto id = owner->GetPlayerId();
    const auto handler =
        // Linux XP2 RVA 0x240e580
        [this, id](const GameCore::Governor::Instance* governor) {
            if (governor->GetOwner() == id)
                SimpleCollection::AddItem(MakeObject(governor, GovernorSubType::Base, 0));
        };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGovernorCreatedEventHandle = signals.OnGovernorAppointed.Subscribe(handler);
    return true;
}

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors>> autoregPlayerGovernors;

} // namespace
