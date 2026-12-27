#include "GameEffects/Collections/OwnerUnit.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/OwnerUnit.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2340e40
const char* OwnerUnit::GetTypeName() { return "COLLECTION_OWNER_UNIT"; }

// Linux XP2 RVA 0x2340e50
void OwnerUnit::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("A unit object that is inferred from the owner rather than the owner itself.  Useful when stacking limitations are necessary.");
    info.ContextInterface<GameEffects::IUnitInterface>();
}

// Linux XP2 RVA 0x2340e70
bool OwnerUnit::GetItems(ModifierObjectReferenceList& items) {
    if (!m_Object) return false;
    items.reserve(1);
    items.push_back(m_Object);
    return true;
}

// Linux XP2 RVA 0x2340ed0
bool OwnerUnit::OnInitialize(const CollectionParameters& parameters) {
    auto* owner = GetOwner()->QueryInterface<IUnitInterface>();
    if (!owner) return false;
    const auto* instance = owner->GetUnit();
    m_Object = MakeObject(instance);
    return m_Object != nullptr;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/OwnerUnit.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit>> autoregOwnerUnit;
}
