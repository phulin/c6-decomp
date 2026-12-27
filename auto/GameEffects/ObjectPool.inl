#pragma once
#include "GameEffects/ObjectPool.hpp"
#include "GameEffects/IModifierObject.hpp"
inline std::vector<std::tuple<int, std::weak_ptr<GameEffects::IModifierObject> >, std::allocator<std::tuple<int, std::weak_ptr<GameEffects::IModifierObject> > > > & GameEffects::ObjectPool::GetObjects() { return m_ReferencesById; }
inline void GameEffects::ObjectPool::SetNextInstanceId(int value) { this->m_NextInstanceId = value; }
