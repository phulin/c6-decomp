#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_OwnerCity.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2340c00
const char* OwnerCity::GetTypeName() { return "COLLECTION_OWNER_CITY"; }

// Linux XP2 RVA 0x2340c10
void OwnerCity::GetTypeInfo(TypeInfo& info) {
    info.Description("A city object that is inferred from the owner rather than the owner itself.  Useful when stacking limitations are necessary.");
    info.ContextInterface<GameEffects::ICityInterface>();
}

// Linux XP2 RVA 0x2340c30
bool OwnerCity::GetItems(ModifierObjectReferenceList& items) {
    if (m_Object) {
        items.reserve(1);
        items.push_back(m_Object);
        return true;
    }
    return false;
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

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity>> autoregOwnerCity;

} // namespace
