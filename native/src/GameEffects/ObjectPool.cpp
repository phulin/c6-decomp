#include "GameEffects/ObjectPool.hpp"

// Linux XP2 RVA 0x23357e0
std::vector<std::tuple<int, std::weak_ptr<GameEffects::IModifierObject> >, std::allocator<std::tuple<int, std::weak_ptr<GameEffects::IModifierObject> > > > & GameEffects::ObjectPool::GetObjects() { return m_ReferencesById; }

// Linux XP2 RVA 0x23350c0
int GameEffects::ObjectPool::GetNextInstanceId() const { return m_NextInstanceId; }

// Linux XP2 RVA 0x23350d0
void GameEffects::ObjectPool::SetNextInstanceId(int value) { this->m_NextInstanceId = value; }
