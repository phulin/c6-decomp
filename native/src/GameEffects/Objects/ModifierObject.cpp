#include "GameEffects/Objects/ModifierObject.hpp"

// Linux XP2 RVA 0x2335940
int GameEffects::Objects::ModifierObject::GetInstanceId() const { return m_InstanceId; }

// Linux XP2 RVA 0x2335950
void GameEffects::Objects::ModifierObject::SetInstanceId(int value) { this->m_InstanceId = value; }

// Linux XP2 RVA 0x2335a20
const std::vector<int, std::allocator<int> > & GameEffects::Objects::ModifierObject::GetOwnedModifiers() const { return m_ModifiersOwnedByThis; }

// Linux XP2 RVA 0x2430a90
GameEffects::SignalWithObject & GameEffects::Objects::ModifierObject::GetOnDestroyed() { return m_OnDestroyedEvent; }
