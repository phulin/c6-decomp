#include "GameCore/Player/EventManager.hpp"

// Linux XP2 RVA 0x2b00540
void GameCore::Player::EventManager::Initialize(GameCore::Player::Instance * value) { this->m_pPlayer = value; }

// Linux XP2 RVA 0x2b00550
void GameCore::Player::EventManager::Reset() {}
