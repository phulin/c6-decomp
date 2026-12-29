#pragma once
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ObjectPool.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
inline std::vector<std::tuple<int, std::weak_ptr<GameEffects::IModifierObject> >, std::allocator<std::tuple<int, std::weak_ptr<GameEffects::IModifierObject> > > > & GameEffects::ObjectPool::GetObjects() { return m_ReferencesById; }
inline void GameEffects::ObjectPool::SetNextInstanceId(int value) { this->m_NextInstanceId = value; }
