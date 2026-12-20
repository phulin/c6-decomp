#pragma once

#include "GameEffects/Factories/CollectionFactory.hpp"
#include "GameEffects/Factories/Factory.inl"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/IModifierCollection.hpp"
#include "GameEffects/IModifierObject.hpp"

#include <tuple>
#include <utility>
#include <vector>

namespace GameEffects::Factories {

// Linux XP2 template CollectionFactory.CollectionFactory
template<class CollectionType>
CollectionFactory<CollectionType>::CollectionFactory()
    : m_TypeId(GameCore::Utilities::MakeHash(CollectionType::GetTypeName())) {}

// Linux XP2 template CollectionFactory.Destroy
template<class CollectionType>
CollectionFactory<CollectionType>::~CollectionFactory() = default;

// Linux XP2 template CollectionFactory.GetTypeId
template<class CollectionType>
CollectionTypeId CollectionFactory<CollectionType>::GetTypeId() const { return m_TypeId; }

// Linux XP2 template CollectionFactory.GetTypeName
template<class CollectionType>
const char* CollectionFactory<CollectionType>::GetTypeName() const {
    return CollectionType::GetTypeName();
}

// Linux XP2 template CollectionFactory.GetTypeInfo
template<class CollectionType>
void CollectionFactory<CollectionType>::GetTypeInfo(TypeInfo& info) const {
    CollectionType::GetTypeInfo(info);
}

// Linux XP2 template CollectionFactory.Create
template<class CollectionType>
ModifierCollectionReference CollectionFactory<CollectionType>::Create(const CollectionParameters& params) {
    if (!params.Owner) return {};
    auto collection = GetExistingCollection(params.Owner->GetInstanceId());
    if (collection) return collection;

    Memory::Allocator<CollectionType> allocator;
    collection = std::allocate_shared<CollectionType>(allocator);
    if (!collection || !collection->Initialize(params)) return {};
    // The registration argument already owns a reference during the second owner query.
    auto registration = collection;
    RegisterExistingCollection(std::move(registration), params.Owner->GetInstanceId());
    return collection;
}

// Linux XP2 template CollectionFactory.GetExistingCollection
template<class CollectionType>
ModifierCollectionReference CollectionFactory<CollectionType>::GetExistingCollection(int ownerId) const {
    for (const auto& [id, weak] : m_Collections) {
        if (id == ownerId) {
            if (auto collection = weak.lock()) return collection;
        }
    }
    return {};
}

// Linux XP2 template CollectionFactory.RegisterExistingCollection
template<class CollectionType>
void CollectionFactory<CollectionType>::RegisterExistingCollection(
    ModifierCollectionReference collection, int ownerId) {
    for (auto& [id, weak] : m_Collections) {
        if (weak.expired()) {
            id = ownerId;
            weak = collection;
            return;
        }
    }
    m_Collections.emplace_back(ownerId, collection);
}

} // namespace GameEffects::Factories
