#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_Owner.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.parts/CollectionFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner>> autoregOwner;
}
