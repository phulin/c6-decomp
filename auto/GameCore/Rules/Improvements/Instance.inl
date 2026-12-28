#pragma once
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Rules/Yields/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/XP2/Context/Instance.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Map/Player/Visibility/Instance.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/PlotCoord.hpp"
inline void GameCore::Rules::Improvements::Instance::HandleImprovementVisResets(GameCore::PlayerTypes) {}
inline void GameCore::Rules::Improvements::Instance::UnitMoved(
    GameCore::Unit::Instance * pkUnit, GameCore::PlotCoord kPreviousLocation) {
    const GameCore::Map::Plot::Instance * pkPlot = pkUnit->GetPlot();
    UnitActivateImprovement(pkUnit, pkPlot);
    UnitTakeMovementDamage(pkUnit, kPreviousLocation);
}
#include "Serialization/OStream.hpp"
#include "GameCore/Definition/ImprovementBuild.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Rules/Buildings/Functions.hpp"
#include "GameCore/Rules/Cities/Functions.hpp"
#include "GameCore/Rules/Civics/Functions.hpp"
#include "GameCore/Rules/Civilizations/Functions.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Diplomacy/Functions.hpp"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Governments/Functions.hpp"
#include "GameCore/Rules/Improvements/Functions.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/ObjectPairing/IDArray.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentIDFromPointer.inl"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/ImprovementPlotVec.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Definition/ImprovementReference.hpp"
#include "GameCore/Events/ImprovementEvent/EventSubTypes.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Tag/Repository.hpp"
#include "Localization/Functions.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Religions/Functions.hpp"
#include "GameCore/Rules/Techs/Functions.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Yields/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Component/IInstance.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/Barbarian/Manager.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Types/Functions.inl"
#include "Types/Vector.inl"
#include "FixedPointT.inl"
#include "Serialization/IStream.inl"
inline void GameCore::Rules::Improvements::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Improvements {
inline uint Instance::GetID() const { return 0xd23c514a; }
}
namespace GameCore::Rules::Improvements {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
inline void GameCore::Rules::Improvements::Instance::Write(::Serialization::OStream &) {}
inline void GameCore::Rules::Improvements::Instance::HandleImprovementVisUpdates(
    const GameCore::Map::Plot::Instance * pkPlot, int iIncrementValue) {
    if (!pkPlot) return;
    if (pkPlot->GetImprovementType() == GameCore::ImprovementTypes(-1)) return;
    const GameCore::Definition::ImprovementReference improvementDef =
        GameCore::Definitions::GetImprovementDefinitions().At(
            static_cast<uint>(pkPlot->GetImprovementType()));
    if (!improvementDef) return;
    const GameCore::Definition::Property * pProp = improvementDef->FindProperty(0x1f3a39fa);
    if (!pProp) return;
    if (static_cast<int>(*pProp) <= 0) return;
    GameCore::Map::Instance * pkMap = GameCore::Context::Globals::EditMap();
    if (!pkMap) return;
    GameCore::Map::Plot::Instance * pkPlotNonConst = pkMap->EditPlot(pkPlot->GetLocation());
    if (!pkPlotNonConst) return;
    const Data::TypedVariant * pState = pkPlot->GetImprovement().GetProperties().FindVariant(0xd4c291d2);
    int iOldValue = 0;
    if (pState) iOldValue = static_cast<int>(*pState);
    pkPlotNonConst->EditImprovement().EditProperties().SetVariant(
        0xd4c291d2, iOldValue + iIncrementValue < 0 ? 0 : iOldValue + iIncrementValue);
    if (iOldValue != 0 && iOldValue + iIncrementValue == 0) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x30ae2a3d, 0xb973bf06), pkPlot->GetLocation());
    }
    if (iOldValue == 0 && iOldValue + iIncrementValue != 0) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x30ae2a3d, 0x6461324a), pkPlot->GetLocation());
    }
}
