#pragma once
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/City/FeatureAppealModifier.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/Eras.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GreatWorkIndex.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Manager.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Game/ArchaeologicalRecord.hpp"
#include "GameCore/Game/ArchaeologySiteList.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/History/Moment.inl"
#include "GameCore/Game/GreatWork.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Game/TempArchaeologicalRecord.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Era.inl"
#include "GameCore/Definition/EraReference.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatWork.inl"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Game/TempVectorRecord.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Eras.inl"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/StartingValues.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "Platform/Memory.hpp"
#include "fastdelegate/MakeDelegate.inl"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "AutoVariableBodies.hpp"
inline void GameCore::Game::Archaeology::DoTurn() {
}
namespace GameCore::Game {
inline void Archaeology::WriteRecord(GameCore::Game::ArtifactType eType, GameCore::PlotCoord kActionPlot, GameCore::PlayerTypes eActingPlayerID, GameCore::EraTypes eActingPlayerEra) {
    WriteRecord(eType, kActionPlot, eActingPlayerID, eActingPlayerEra, PlayerTypes::NO_PLAYER, EraTypes::NO_ERA);
}
}
namespace GameCore::Game {
inline int Archaeology::GetPlayerCount(GameCore::PlayerTypes ePlayer) {
    return m_aPlayerCounts[static_cast<uint>(ePlayer)];
}
}
namespace GameCore::Game {
inline bool Archaeology::CreateCustomAntiquitySite(GameCore::Game::ArtifactType eArtifactType,
                                            GameCore::PlayerTypes eActingPlayer,
                                            const GameCore::PlotCoord & kLocation) {
    if (eArtifactType == GameCore::Game::ArtifactType::NO_TYPE ||
        eActingPlayer == GameCore::PlayerTypes::NO_PLAYER) return false;
    GameCore::Map::Instance * map = Context::Globals::EditMap();
    GameCore::Map::Plot::Instance * plot = map->EditPlot(kLocation);
    if (!plot) return false;
    const GameCore::ResourceTypes resource = GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(
        GameCore::Utilities::MakeHash(plot->IsWater() ? "RESOURCE_SHIPWRECK" : "RESOURCE_ANTIQUITY_SITE")));
    if (resource == GameCore::ResourceTypes::NO_RESOURCE) return false;
    const GameCore::EraTypes era = Context::Globals::GetPlayer(eActingPlayer).GetEras().GetEra();
    WriteRecord(eArtifactType, kLocation, eActingPlayer, era);
    map->GetResourceBuilder().SetResourceType(plot, resource, 1);
    return true;
}
}
