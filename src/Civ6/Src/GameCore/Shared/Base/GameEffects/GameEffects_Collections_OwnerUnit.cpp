#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_OwnerUnit.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.parts/CollectionFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit>> autoregOwnerUnit;
}
