#pragma once

#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Factories/Factory.hpp"
#include "GameEffects/IModifierCollection.hpp"
#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/IModifierObject.hpp"

#include <tuple>
#include <utility>
#include <vector>

namespace GameEffects::Factories {

template<class CollectionType>
class CollectionFactory : public IModifierCollectionFactory {
public:
    // Linux XP2 template CollectionFactory.CollectionFactory
    CollectionFactory() : m_TypeId(GameCore::Utilities::MakeHash(CollectionType::GetTypeName())) {}

    // Linux XP2 template CollectionFactory.Destroy
    ~CollectionFactory() override = default;

    // Linux XP2 template CollectionFactory.GetTypeId
    CollectionTypeId GetTypeId() const override { return m_TypeId; }

    // Linux XP2 template CollectionFactory.GetTypeName
    const char* GetTypeName() const override { return CollectionType::GetTypeName(); }

    // Linux XP2 template CollectionFactory.GetTypeInfo
    void GetTypeInfo(TypeInfo& info) const override { CollectionType::GetTypeInfo(info); }

    // Linux XP2 template CollectionFactory.Create
    ModifierCollectionReference Create(const CollectionParameters& params) override {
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

private:
    // Linux XP2 template CollectionFactory.GetExistingCollection
    ModifierCollectionReference GetExistingCollection(int ownerId) const {
        for (const auto& [id, weak] : m_Collections) {
            if (id == ownerId) {
                if (auto collection = weak.lock()) return collection;
            }
        }
        return {};
    }

    // Linux XP2 template CollectionFactory.RegisterExistingCollection
    void RegisterExistingCollection(ModifierCollectionReference collection, int ownerId) {
        for (auto& [id, weak] : m_Collections) {
            if (weak.expired()) {
                id = ownerId;
                weak = collection;
                return;
            }
        }
        m_Collections.emplace_back(ownerId, collection);
    }

    CollectionTypeId m_TypeId;
    std::vector<std::tuple<int, std::weak_ptr<IModifierCollection>>> m_Collections;
};

} // namespace GameEffects::Factories
