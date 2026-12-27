#include "GameCore/Combat/Manager.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Rules/Combat/Functions.cpp.h"

namespace GameCore::Rules::Combat {

// Linux XP2 RVA 0x2be18e0
bool TestAdjacentEnemyUnits(const GameCore::District::Instance* pkDistrict,
                            GameCore::PlayerTypes eEnemy,
                            std::function<bool(const GameCore::Unit::Instance*)> kFunc) {
    if (!GameCore::Combat::Manager::IsEnemy(eEnemy, pkDistrict->GetOwner())) return false;

    const GameCore::Map::Instance& kMap = GameCore::Map::GetInstance();
    const GameCore::Map::UnitContainer& kMapUnits = kMap.GetUnits();
    for (int i = 0; i < 6; ++i) {
        const GameCore::Map::Plot::Instance* pAdjacentPlot =
            kMap.GetAdjacentPlot(pkDistrict->GetLocation(), static_cast<GameCore::DirectionTypes>(i));
        if (pAdjacentPlot) {
            for (int iLayerIndex = 0; iLayerIndex < kMapUnits.GetLayerCount(); ++iLayerIndex) {
                const GameCore::Map::ComponentIDFixedVector& kPlotUnits =
                    kMapUnits.GetUnitsByIndex(pAdjacentPlot->GetLocation(), iLayerIndex);
                for (auto itr = kPlotUnits.begin(); itr != kPlotUnits.end(); ++itr) {
                    GameCore::Unit::Instance* pkLoopUnit = GameCore::Unit::CManager::EditUnit(*itr);
                    if (pkLoopUnit && !pkLoopUnit->IsDelayedDeath() &&
                        pkLoopUnit->GetOwner() == eEnemy && kFunc(pkLoopUnit)) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

} // namespace GameCore::Rules::Combat
