#include "GameEffects/Collections/Owner.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/Owner.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2326fa0
const char* Owner::GetTypeName() { return "COLLECTION_OWNER"; }

// Linux XP2 RVA 0x2326fb0
void Owner::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x2326fc0
bool Owner::GetItems(ModifierObjectReferenceList& items) {
    items.reserve(1);
    items.push_back(GetOwner());
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/Owner.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner>> autoregOwner;
}
