#pragma once

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include <memory>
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
    RegisterExistingCollection(collection, params.Owner->GetInstanceId());
    return collection;
}

// Linux XP2 template CollectionFactory.GetExistingCollection
template<class CollectionType>
ModifierCollectionReference CollectionFactory<CollectionType>::GetExistingCollection(int ownerId) const {
    for (const auto& c6b29 : m_Collections) { auto& id = std::get<0>(c6b29); (void)id; auto& weak = std::get<1>(c6b29); (void)weak;
        if (ownerId == id) {
            if (auto collection = weak.lock()) return std::move(collection);
        }
    }
    return {};
}

// Linux XP2 template CollectionFactory.RegisterExistingCollection
template<class CollectionType>
void CollectionFactory<CollectionType>::RegisterExistingCollection(
    ModifierCollectionReference collection, int ownerId) {
    for (auto& c6b30 : m_Collections) { auto& id = std::get<0>(c6b30); (void)id; auto& weak = std::get<1>(c6b30); (void)weak;
        if (weak.expired()) {
            id = ownerId;
            weak = collection;
            return;
        }
    }
    m_Collections.emplace_back(ownerId, collection);
}

} // namespace GameEffects::Factories
