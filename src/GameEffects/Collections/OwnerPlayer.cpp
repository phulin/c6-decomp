#include "GameEffects/Collections/OwnerPlayer.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ExternalTypes.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2460e90
OwnerPlayer::OwnerPlayer(Simulation::Modifiers::Collections::Roster& data)
    : RosterCollection(data) {}

// Linux XP2 RVA 0x2430d70
// Linux XP2 RVA 0x2430da0
OwnerPlayer::~OwnerPlayer() = default;

// Linux XP2 RVA 0x2340d20
const char* OwnerPlayer::GetTypeName() { return "COLLECTION_OWNER_PLAYER"; }

// Linux XP2 RVA 0x2340d30
void OwnerPlayer::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("A player object that is inferred from the owner rather than the owner itself.  Useful when stacking limitations are necessary.");
    info.ContextInterface<GameEffects::IPlayerInterface>();
}

// Linux XP2 RVA 0x2340d50
bool OwnerPlayer::GetItems(Simulation::Modifiers::Objects& items) {
    if (!m_Object) return false;
    items.reserve(1);
    items.push_back(m_Object);
    return true;
}

// Linux XP2 RVA 0x2340db0
bool OwnerPlayer::OnInitialize() {
    IModifierObject* object = GetOwner().get();
    const auto* owner = object ? object->QueryInterface<IPlayerInterface>() : nullptr;
    if (!owner || !data_.team_objects) return false;
    m_Object = data_.team_objects->MakeObject(owner->GetPlayer());
    return bool(m_Object);
}

} // namespace GameEffects::Collections
