#include "FAutoVariableAccess.inl"
#include "GameCore/Barbarian/Manager.hpp"

// Linux XP2 RVA 0x21a36b0
const GameCore::Barbarian::ClansManager & GameCore::Barbarian::Manager::GetClansManager() const {
    return m_kClansManager.get();
}
