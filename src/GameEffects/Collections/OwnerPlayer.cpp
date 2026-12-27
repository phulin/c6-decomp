#include "GameEffects/Collections/OwnerPlayer.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/OwnerPlayer.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2340d20
const char* OwnerPlayer::GetTypeName() { return "COLLECTION_OWNER_PLAYER"; }

// Linux XP2 RVA 0x2340d30
void OwnerPlayer::GetTypeInfo(TypeInfo& info) {
    info.Description("A player object that is inferred from the owner rather than the owner itself.  Useful when stacking limitations are necessary.");
    info.ContextInterface<GameEffects::IPlayerInterface>();
}

// Linux XP2 RVA 0x2340d50
bool OwnerPlayer::GetItems(ModifierObjectReferenceList& items) {
    if (!m_Object) return false;
    items.reserve(1);
    items.push_back(m_Object);
    return true;
}

// Linux XP2 RVA 0x2340db0
bool OwnerPlayer::OnInitialize(const CollectionParameters& parameters) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner) return false;
    const auto* instance = owner->GetPlayer();
    m_Object = MakeObject(instance);
    return m_Object != nullptr;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/OwnerPlayer.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer>> autoregOwnerPlayer;
}
