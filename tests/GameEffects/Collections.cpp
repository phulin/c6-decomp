#include "GameEffects/Collections/Owner.hpp"
#include "GameEffects/Collections/OwnerUnit.hpp"
#include "GameEffects/Collections/AllPlotYields.hpp"
#include "GameEffects/Collections/MajorOpposingPlayers.hpp"
#include "GameEffects/Collections/MajorOpposingTeams.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Message/Signal.inl"
#include <cassert>
#include <string_view>

using namespace GameEffects;
using namespace GameEffects::Collections;
using namespace std::literals;

// Exercise protected notification methods on the base shared by the final collections.
struct NotificationCollection : SimpleCollection {
    bool GetItems(ModifierObjectReferenceList&) override { return false; }
    using SimpleCollection::AddItem;
    using SimpleCollection::RemoveItem;
    using SimpleCollection::Invalidate;
};

int main() {
    auto owner = std::make_shared<Owner>();
    assert(!owner->IsStreamingCollection());
    assert(!owner->GetOwner());
    ModifierObjectReferenceList items;
    items.resize(2);
    assert(owner->Items(items));
    assert(items.size() == 1 && !items.front());
    std::string value = "unchanged";
    assert(!owner->GetMetaDataValue("name", {}, 1, value));
    assert(value == "unchanged");

    auto collection = std::make_shared<NotificationCollection>();
    int notifications = 0;
    auto changes = collection->GetOnItemsAddedOrRemoved().Subscribe(
        [&](ModifierObjectReference& object, bool added) {
            assert(!object);
            assert(added == (notifications == 0));
            ++notifications;
        });
    collection->AddItem({});
    collection->RemoveItem({});
    assert(notifications == 2);
    assert(changes.Unsubscribe());
    collection->AddItem({});
    assert(notifications == 2);

    std::weak_ptr<NotificationCollection> observer = collection;
    GameCore::Message::Handle invalidated;
    invalidated = collection->GetOnChanged().Subscribe([&] {
        collection.reset();
        assert(!observer.expired());
        invalidated.clear();
    });
    collection->Invalidate();
    assert(observer.expired());

    TypeInfo info;
    AllPlotYields::GetTypeInfo(info);
    assert(info.GetCommonName() == "AllPlotYields"sv);
    OwnerUnit::GetTypeInfo(info);
    assert(info.GetDescription() == "A unit object that is inferred from the owner rather than the owner itself.  Useful when stacking limitations are necessary."sv);
    MajorOpposingPlayers::GetTypeInfo(info);
    assert(info.GetDescription() == "A collection of all major players EXCEPT those in the owner's team."sv);
    MajorOpposingTeams::GetTypeInfo(info);
    assert(info.GetDescription() == "A collection of all teams containing major players EXCEPT the owner team."sv);
}
