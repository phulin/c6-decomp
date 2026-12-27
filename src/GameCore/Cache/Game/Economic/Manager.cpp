#include "EASTL/vector.h"
#include "GameCore/Cache/Game/Economic/Manager.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Economic/PlayerCorporation.hpp"
#include "GameCore/Game/Economic/PlayerIndustry.hpp"
#include "GameCore/Game/Economic/ResourceMonopolySummary.hpp"
#include "au/GameCore/Cache/Game/Economic/Manager.cpp.h"

namespace GameCore::Cache::Game::Economic {





// Linux XP2 RVA 0x2747e50
void Manager::Initialize(const GameCore::Game::Economic::Manager* pkParent, bool) {
    m_pkParent = pkParent;
    Update(pkParent, false, false);
}







} // namespace GameCore::Cache::Game::Economic
