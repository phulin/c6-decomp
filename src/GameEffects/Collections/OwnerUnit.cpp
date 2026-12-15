#include "GameEffects/Collections/OwnerUnit.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ExternalTypes.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2461720
OwnerUnit::OwnerUnit(Simulation::Modifiers::Collections::Roster& data)
    : RosterCollection(data) {}

// Linux XP2 RVA 0x2430dc0
// Linux XP2 RVA 0x2430df0
OwnerUnit::~OwnerUnit() = default;

// Linux XP2 RVA 0x2340e40
const char* OwnerUnit::GetTypeName() { return "COLLECTION_OWNER_UNIT"; }

// Linux XP2 RVA 0x2340e50
void OwnerUnit::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("A unit object that is inferred from the owner rather than the owner itself.  Useful when stacking limitations are necessary.");
    info.ContextInterface<GameEffects::IUnitInterface>();
}

// Linux XP2 RVA 0x2340e70
bool OwnerUnit::GetItems(Simulation::Modifiers::Objects& items) {
    if (!m_Object) return false;
    items.reserve(1);
    items.push_back(m_Object);
    return true;
}

// Linux XP2 RVA 0x2340ed0
bool OwnerUnit::OnInitialize() {
    IModifierObject* object = GetOwner().get();
    const auto* owner = object ? object->QueryInterface<IUnitInterface>() : nullptr;
    if (!owner || !data_.team_objects) return false;
    m_Object = data_.team_objects->MakeObject(owner->GetUnit());
    return bool(m_Object);
}

} // namespace GameEffects::Collections
