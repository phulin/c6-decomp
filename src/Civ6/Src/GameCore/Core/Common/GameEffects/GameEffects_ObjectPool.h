#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { class IModifierObject; }
namespace Types { struct guid_t; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects {

class ObjectPool {
    int m_NextInstanceId;
    std::map<::Types::guid_t, std::vector<std::weak_ptr<GameEffects::IModifierObject>, std::allocator<std::weak_ptr<GameEffects::IModifierObject> > >, std::less<::Types::guid_t>, std::allocator<std::pair<const ::Types::guid_t, std::vector<std::weak_ptr<GameEffects::IModifierObject>, std::allocator<std::weak_ptr<GameEffects::IModifierObject> > > > > > m_ReferencesByType;
    std::vector<std::tuple<int, std::weak_ptr<GameEffects::IModifierObject> >, std::allocator<std::tuple<int, std::weak_ptr<GameEffects::IModifierObject> > > > m_ReferencesById;
    int m_NextTemporaryInstanceId;
    std::map<::Types::guid_t, std::vector<std::weak_ptr<GameEffects::IModifierObject>, std::allocator<std::weak_ptr<GameEffects::IModifierObject> > >, std::less<::Types::guid_t>, std::allocator<std::pair<const ::Types::guid_t, std::vector<std::weak_ptr<GameEffects::IModifierObject>, std::allocator<std::weak_ptr<GameEffects::IModifierObject> > > > > > m_TemporaryReferencesByType;
    std::vector<std::tuple<int, std::weak_ptr<GameEffects::IModifierObject> >, std::allocator<std::tuple<int, std::weak_ptr<GameEffects::IModifierObject> > > > m_TemporaryReferencesById;
public:
    // XP2 declaration 0x2335030
    ObjectPool();
    // XP2 declaration 0x2335090
    ~ObjectPool() = default;
    ObjectPool(const GameEffects::ObjectPool &);
    ObjectPool(GameEffects::ObjectPool &&);
    GameEffects::ObjectPool & operator=(const GameEffects::ObjectPool &);
    GameEffects::ObjectPool & operator=(GameEffects::ObjectPool &&);
    // XP2 declaration 0x23353a0
    GameEffects::ModifierObjectReference Share(GameEffects::ModifierObjectReference obj);
    // XP2 declaration 0x23357e0
    std::vector<std::tuple<int, std::weak_ptr<GameEffects::IModifierObject> >, std::allocator<std::tuple<int, std::weak_ptr<GameEffects::IModifierObject> > > > & GetObjects();
    // XP2 declaration 0x23289f0
    void ClearObjects();
    // XP2 declaration 0x2335770
    GameEffects::ModifierObjectReference FindObject(int id);
    // XP2 declaration 0x23350c0
    int GetNextInstanceId() const;
    // XP2 declaration 0x23350d0
    void SetNextInstanceId(int id);
    // XP2 declaration 0x23350e0
    void Trim();
protected:
    // XP2 declaration 0x2335530
    void Append(GameEffects::ModifierObjectReference obj);
};

} // namespace GameEffects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
inline std::vector<std::tuple<int, std::weak_ptr<GameEffects::IModifierObject> >, std::allocator<std::tuple<int, std::weak_ptr<GameEffects::IModifierObject> > > > & GameEffects::ObjectPool::GetObjects() { return m_ReferencesById; }
inline void GameEffects::ObjectPool::SetNextInstanceId(int value) { this->m_NextInstanceId = value; }
