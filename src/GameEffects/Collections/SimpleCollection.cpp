#include "GameEffects/Collections/SimpleCollection.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Message/SignalBase/CollectorDefault.inl"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Memory/Allocator.inl"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2327150
bool SimpleCollection::IsStreamingCollection() const {
    return false;
}

// Linux XP2 RVA 0x2327210
void SimpleCollection::PushTextArguments(LocalizedString&) const {}

// Linux XP2 RVA 0x2327030
SimpleCollection::SimpleCollection() : m_OnChangedEvent(nullptr), m_OnItemsAddedOrRemovedEvent(nullptr) {}

// Linux XP2 RVA 0x24309e0
// Linux XP2 RVA 0x2430a20
SimpleCollection::~SimpleCollection() = default;

// Linux XP2 RVA 0x23270e0
bool SimpleCollection::Initialize(const CollectionParameters& parameters) {
    m_Owner = parameters.Owner;
    return OnInitialize(parameters);
}

// Linux XP2 RVA 0x2327160
bool SimpleCollection::Items(ModifierObjectReferenceList& items) {
    items.clear();
    if (GetItems(items)) return true;
    items.clear();
    return false;
}

// Linux XP2 RVA 0x2327220
bool SimpleCollection::GetMetaDataValue(const std::string&, ModifierObjectReference,
                                        int, GameCore::FixedPoint&) const {
    return false;
}

// Linux XP2 RVA 0x2327230
bool SimpleCollection::GetMetaDataValue(const std::string&, ModifierObjectReference,
                                        int, std::string&) const {
    return false;
}

// Linux XP2 RVA 0x2327240
bool SimpleCollection::References(const ModifierObjectReference& object) const {
    const auto objectId = object->GetInstanceId();
    return m_Owner->GetInstanceId() == objectId;
}

// Linux XP2 RVA 0x2327270
void SimpleCollection::ObjectDestroyed(const ModifierObjectReference&) {}

// Linux XP2 RVA 0x2327280
Signal& SimpleCollection::GetOnChanged() {
    return m_OnChangedEvent;
}

// Linux XP2 RVA 0x2327290
auto SimpleCollection::GetOnItemsAddedOrRemoved() -> decltype(m_OnItemsAddedOrRemovedEvent)& {
    return m_OnItemsAddedOrRemovedEvent;
}

// Linux XP2 RVA 0x2327020
const ModifierObjectReference& SimpleCollection::GetOwner() const {
    return m_Owner;
}

// Linux XP2 RVA 0x23272a0
void SimpleCollection::AddItem(ModifierObjectReference item) {
    const auto keepAlive = shared_from_this();
    m_OnItemsAddedOrRemovedEvent.Dispatch(item, true);
}

// Linux XP2 RVA 0x2327300
void SimpleCollection::RemoveItem(ModifierObjectReference item) {
    const auto keepAlive = shared_from_this();
    m_OnItemsAddedOrRemovedEvent.Dispatch(item, false);
}

// Linux XP2 RVA 0x2327360
void SimpleCollection::Invalidate() {
    const auto keepAlive = shared_from_this();
    m_OnChangedEvent.Dispatch();
}

// Linux XP2 RVA 0x23273b0
bool SimpleCollection::OnInitialize(const CollectionParameters& parameters) {
    return true;
}

} // namespace GameEffects::Collections
