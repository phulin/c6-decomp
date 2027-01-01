#include <tuple>

#include <memory>

#include <vector>

// XP2 declaration 0x2335000
bool HasNoOutstandingReferences(const std::vector<std::tuple<int, std::weak_ptr<GameEffects::IModifierObject> >, std::allocator<std::tuple<int, std::weak_ptr<GameEffects::IModifierObject> > > > & objects);

namespace GameEffects {

 class IModifierObject;

} // namespace GameEffects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ObjectPool.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "CivTech/Libs/Types/Types_GUID.h"

#include <algorithm>

#include <cstdlib>

class ObjectPoolComparer {
    using IndexedObject = std::tuple<int, std::weak_ptr<GameEffects::IModifierObject>>;

public:
    bool operator()(const IndexedObject&, const IndexedObject&) const;

    // Linux XP2 RVA 0x2449040
    bool operator()(const IndexedObject& entry, int id) const { return std::get<0>(entry) < id; }

    // Linux XP2 RVA 0x2449050
    bool operator()(int id, const IndexedObject& entry) const { return id < std::get<0>(entry); }
};

namespace GameEffects {

// Linux XP2 RVA 0x2335030
ObjectPool::ObjectPool()
    : m_NextInstanceId(1),
      m_ReferencesByType(),
      m_ReferencesById(),
      m_NextTemporaryInstanceId(-1),
      m_TemporaryReferencesByType(),
      m_TemporaryReferencesById() {}

} // namespace GameEffects

// Linux XP2 RVA 0x23350c0
int GameEffects::ObjectPool::GetNextInstanceId() const { return m_NextInstanceId; }

namespace GameEffects {

// Linux XP2 RVA 0x23350e0
void ObjectPool::Trim() {
    const auto removeExpiredWeak =
        // Linux XP2 RVA 0x23f94b0
        [](std::weak_ptr<IModifierObject>& object) {
            return object.expired();
        };
    for (auto& entry : m_ReferencesByType) {
        auto& objects = entry.second;
        objects.erase(std::remove_if(objects.begin(), objects.end(), removeExpiredWeak), objects.end());
    }
    for (auto& entry : m_TemporaryReferencesByType) {
        auto& objects = entry.second;
        objects.erase(std::remove_if(objects.begin(), objects.end(), removeExpiredWeak), objects.end());
    }
    const auto removeExpiredTuple =
        // Linux XP2 RVA 0x23f94d0
        [](const std::tuple<int, std::weak_ptr<IModifierObject> >& entry) {
            return std::get<1>(entry).expired();
        };
    auto first = std::remove_if(m_ReferencesById.begin(), m_ReferencesById.end(), removeExpiredTuple);
    auto second = std::remove_if(m_TemporaryReferencesById.begin(), m_TemporaryReferencesById.end(), removeExpiredTuple);
    m_ReferencesById.erase(first, m_ReferencesById.end());
    m_TemporaryReferencesById.erase(second, m_TemporaryReferencesById.end());
}

// Linux XP2 RVA 0x23353a0
ModifierObjectReference ObjectPool::Share(ModifierObjectReference obj) {
    if (obj->IsTemporary()) {
        const Types::guid_t typeId = obj->GetTypeId();
        const auto it = m_TemporaryReferencesByType.find(typeId);
        if (it != m_TemporaryReferencesByType.end()) {
            for (const auto& wp : it->second) {
                auto sp = wp.lock();
                if (sp && sp->Equals(*obj)) return sp;
            }
        }
    } else {
        const Types::guid_t typeId = obj->GetTypeId();
        const auto it = m_ReferencesByType.find(typeId);
        if (it != m_ReferencesByType.end()) {
            for (const auto& wp : it->second) {
                auto sp = wp.lock();
                if (sp && sp->Equals(*obj)) return sp;
            }
        }
    }

    Append(obj);
    return obj;
}

// Linux XP2 RVA 0x2335770
ModifierObjectReference ObjectPool::FindObject(int id) {
    if (id > 0) {
        const auto range = std::equal_range(m_ReferencesById.begin(), m_ReferencesById.end(), id, ObjectPoolComparer());
        if (range.first == range.second) return ModifierObjectReference();
        return std::get<1>(*range.first).lock();
    }
    if (id < 0) {
        const auto range = std::equal_range(m_TemporaryReferencesById.begin(), m_TemporaryReferencesById.end(), std::abs(id), ObjectPoolComparer());
        if (range.first == range.second) return ModifierObjectReference();
        return std::get<1>(*range.first).lock();
    }
    return ModifierObjectReference();
}

// Linux XP2 RVA 0x23289f0
void ObjectPool::ClearObjects() {
    m_ReferencesById.clear();
    m_ReferencesByType.clear();
    m_TemporaryReferencesById.clear();
    m_TemporaryReferencesByType.clear();
}

// Linux XP2 RVA 0x2335530
void ObjectPool::Append(ModifierObjectReference obj) {
    if (obj->IsTemporary()) {
        auto result = m_TemporaryReferencesByType.emplace(obj->GetTypeId(),
            std::vector<std::weak_ptr<IModifierObject> >());
        if (m_TemporaryReferencesById.size() == m_TemporaryReferencesById.capacity()
            || result.first->second.size() == result.first->second.capacity()) {
            Trim();
        }
        obj->SetInstanceId(m_NextTemporaryInstanceId);
        m_TemporaryReferencesById.emplace_back(std::abs(m_NextTemporaryInstanceId), obj);
        result.first->second.emplace_back(obj);
        --m_NextTemporaryInstanceId;
    } else {
        auto result = m_ReferencesByType.emplace(obj->GetTypeId(),
            std::vector<std::weak_ptr<IModifierObject> >());
        if (m_ReferencesById.size() == m_ReferencesById.capacity()
            || result.first->second.size() == result.first->second.capacity()) {
            Trim();
        }
        obj->SetInstanceId(m_NextInstanceId);
        m_ReferencesById.emplace_back(m_NextInstanceId, obj);
        result.first->second.emplace_back(obj);
        ++m_NextInstanceId;
    }
}

ObjectPool::~ObjectPool() = default;

} // namespace GameEffects

std::vector<std::tuple<int, std::weak_ptr<GameEffects::IModifierObject> >, std::allocator<std::tuple<int, std::weak_ptr<GameEffects::IModifierObject> > > > & GameEffects::ObjectPool::GetObjects() { return m_ReferencesById; }

void GameEffects::ObjectPool::SetNextInstanceId(int value) { this->m_NextInstanceId = value; }
