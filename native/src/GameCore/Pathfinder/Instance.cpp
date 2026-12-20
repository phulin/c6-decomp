#include "GameCore/Pathfinder/Instance.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Planning/PlotsOnly.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Pathfinder/InitializationParameters.hpp"
#include "GameCore/Pathfinder/ResultNodeArray.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "RecycledIDContainer.hpp"

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x2a50340
Instance::Instance() = default;

} // namespace GameCore::Pathfinder

// Linux XP2 RVA 0x294abf0
GameCore::Pathfinder::WorkingNode * GameCore::Pathfinder::Instance::GetLastNode() { return m_pBest; }

// Linux XP2 RVA 0x294aac0
int GameCore::Pathfinder::Instance::GetHeight() const { return m_iRows; }

// Linux XP2 RVA 0x294aab0
int GameCore::Pathfinder::Instance::GetWidth() const { return m_iColumns; }

// Linux XP2 RVA 0x2d063e0
bool GameCore::Pathfinder::Instance::IsWrapX() const { return m_bWrapX; }

// Linux XP2 RVA 0x2d063f0
bool GameCore::Pathfinder::Instance::IsWrapY() const { return m_bWrapY; }

// Linux XP2 RVA 0x2c10d80
int GameCore::Pathfinder::Instance::GetStartX() const { return m_iXstart; }

// Linux XP2 RVA 0x2c10d90
int GameCore::Pathfinder::Instance::GetStartY() const { return m_iYstart; }

// Linux XP2 RVA 0x294ac20
int GameCore::Pathfinder::Instance::GetDestX() const { return m_iXdest; }

// Linux XP2 RVA 0x294ac30
int GameCore::Pathfinder::Instance::GetDestY() const { return m_iYdest; }

// Linux XP2 RVA 0x294a960
int GameCore::Pathfinder::Instance::GetInfo() const { return m_iInfo; }

// Linux XP2 RVA 0x294aae0
void GameCore::Pathfinder::Instance::ForceReset() { m_bForceReset = true; }

// Linux XP2 RVA 0x294add0
void GameCore::Pathfinder::Instance::SetAbort(bool value) { this->m_bAbort = value; }

// Linux XP2 RVA 0x294a930
void * GameCore::Pathfinder::Instance::GetScratchPointer1() { return m_pScratchPtr1; }

// Linux XP2 RVA 0x2949bf0
void GameCore::Pathfinder::Instance::SetScratchPointer1(void * value) { this->m_pScratchPtr1 = value; }

// Linux XP2 RVA 0x294ab80
void GameCore::Pathfinder::Instance::SetScratchPointer2(void * value) { this->m_pScratchPtr2 = value; }
