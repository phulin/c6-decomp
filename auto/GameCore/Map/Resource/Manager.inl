#pragma once
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
inline int GameCore::Map::Resource::Manager::ScorePlotForResourceMove(
    GameCore::Map::Plot::Instance* pkOriginPlot, const GameCore::Map::Plot::Instance* pkTargetPlot, uint uiIndex) {
    GameCore::Map::Resource::Builder& kBuilder = GameCore::Context::Globals::EditMap()->GetResourceBuilder();
    const GameCore::ResourceTypes eResourceToMove = pkOriginPlot->GetResourceType();
    int iScore = 0;
    if (!kBuilder.CanHaveResource(pkTargetPlot, eResourceToMove, false)) return iScore;

    const int iDistance = GameCore::Context::Globals::GetMap()->GetPlotDistance(
        pkOriginPlot->GetLocation(), pkTargetPlot->GetLocation());
    iScore = (3 - iDistance) * 400;
    if (pkOriginPlot->GetTerrainType() == pkTargetPlot->GetTerrainType()) iScore += 200;
    if (pkOriginPlot->GetFeatureType() == pkTargetPlot->GetFeatureType()) iScore += 100;
    if (pkOriginPlot->GetOwner() == pkTargetPlot->GetOwner()) iScore += 50;
    return iScore + uiIndex;
}
