#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_OwnerPlayer.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.parts/CollectionFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer>> autoregOwnerPlayer;
}
