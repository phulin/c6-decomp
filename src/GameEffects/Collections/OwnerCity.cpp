#include "GameEffects/Collections/OwnerCity.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/OwnerCity.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2340c10
void OwnerCity::GetTypeInfo(TypeInfo& info) {
    info.Description("A city object that is inferred from the owner rather than the owner itself.  Useful when stacking limitations are necessary.");
    info.ContextInterface<GameEffects::ICityInterface>();
}

// Linux XP2 RVA 0x2340c00
const char* OwnerCity::GetTypeName() { return "COLLECTION_OWNER_CITY"; }

// Linux XP2 RVA 0x2340c30
bool OwnerCity::GetItems(ModifierObjectReferenceList& items) {
    if (!m_Object) return false;
    items.reserve(1);
    items.push_back(m_Object);
    return true;
}

// Linux XP2 RVA 0x2340c90
bool OwnerCity::OnInitialize(const CollectionParameters& parameters) {
    auto* owner = GetOwner()->QueryInterface<ICityInterface>();
    if (!owner) return false;
    const auto* instance = owner->GetCity();
    if (!instance) return false;
    m_Object = MakeObject(instance);
    return m_Object != nullptr;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/OwnerCity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity>> autoregOwnerCity;
}
