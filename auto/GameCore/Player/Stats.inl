#pragma once
#include "GameCore/Player/Stats.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Player/TreasuryAccess.inl"
#include "c6elems.hpp"
#include "GameCore/Congress/Discussion.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Player/ReligionAccess.inl"
#include "Localization/String.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameAttribute.inl"
#include "GameCore/Definition/TerrainClass.inl"
#include "GameCore/Definition/Terrain.inl"
#include "GameCore/Player/Instance.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/Plot/TerrainAccess.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "AutoVariable/Functions.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "Types/Vector.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableCopy.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameAttribute.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/PlayerRandomDamageArray.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/GreatWorkListIndex.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
namespace GameCore::Player {
inline int Stats::GetMetCityStateWarCounts(GameCore::PlayerTypes otherPlayer) const {
    return m_aCityStateWarCounts.get()[static_cast<size_t>(otherPlayer)];
}
}
namespace GameCore::Player {
inline int Stats::GetBarbariansKilled() const {
    return m_iBarbariansKilled.get();
}
}
namespace GameCore::Player {
inline int Stats::GetBarbarianCampsCleared() const {
    return m_iBarbarianCampsCleared.get();
}
}
namespace GameCore::Player {
inline int Stats::GetWMDCityHits() const noexcept {
    return m_iWMDCityHits.get();
}
}
namespace GameCore::Player {
inline int Stats::GetNumCitiesAnnexed() const {
    return m_iCitiesAnnexed.get();
}
}
namespace GameCore::Player {
inline int Stats::GetNumCitiesRevolted() const {
    return m_iCitiesRevolted.get();
}
}
namespace GameCore::Player {
inline void Stats::ChangeBarbarianCampsCleared(int iDelta) {
    m_iBarbarianCampsCleared += iDelta;
}
}
namespace GameCore::Player {
inline int Stats::GetNumCivicsCompleted() const {
    return GetNumCivicsCulturevated();
}
}
namespace GameCore::Player {
inline void Stats::ChangeBarbariansKilled(int iDelta) {
    m_iBarbariansKilled += iDelta;
}
}
namespace GameCore::Player {
inline void Stats::ChangeNumPillagedTiles(int iDelta) {
    m_iTilesPillaged += iDelta;
}
}
namespace GameCore::Player {
inline void Stats::ChangeMetCityStateWarCounts(GameCore::PlayerTypes otherPlayer, int delta) {
    m_aCityStateWarCounts.edit()[static_cast<size_t>(otherPlayer)] += delta;
}
}
namespace GameCore::Player {
inline void Stats::ChangePlayerRevived(GameCore::PlayerTypes otherPlayer, bool newData) {
    m_aPlayersRevived.edit()[static_cast<size_t>(otherPlayer)] = newData;
}
}
namespace GameCore::Player {
inline bool Stats::GetHasRevivedPlayer(GameCore::PlayerTypes otherPlayer) const {
    return m_aPlayersRevived.get()[static_cast<size_t>(otherPlayer)] != 0;
}
}
inline int GameCore::Player::Stats::GetNumtTilesPillaged() const { return m_iTilesPillaged.get(); }
namespace GameCore::Player {
inline bool Stats::IsUnitAffectMaxStrengthStats(GameCore::UnitTypes eUnitType) const {
    if (int(eUnitType) == -1) return false;
    const auto * unit = Definitions::GetUnitDefinitions().At(uint32(eUnitType));
    if (!unit) return false;
    if (Definition::Utility::NameToDomainType(unit->GetDomainHash()) == GameCore::DomainTypes::DOMAIN_AIR) return false;
    if (unit->GetProperty(0x36c125c9u)) return false;

    const auto * unitXP2 = Definitions::GetUnit_XP2Definitions().Find(unit->GetTypeHash());
    if (unitXP2 && !unitXP2->IsCanFormMilitaryFormation()) return false;
    return true;
}
}
namespace GameCore::Player {
inline int Stats::GetMaxBombardStrengthTrained() const {
    return m_iMaxBombardStrengthTrained.get();
}
}
namespace GameCore::Player {
inline void Stats::OnPlayerPlacedFeature(GameCore::Map::Plot::Instance * pPlot, GameCore::FeatureTypes placedFeatureType) {}
}
namespace GameCore::Player {
inline const GameCore::Player::Instance & Stats::GetPlayer() const {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline void Stats::IncrementNumUnitsConstructed(UnitTypes eUnit) {
    const auto index = static_cast<uint>(eUnit);
    if (index >= Definitions::GetUnitDefinitions().GetCount()) return;
    auto& count = m_aiNumUnitsConstructed.edit()[index];
    count = static_cast<int>(static_cast<uint>(count) + 1);
}
}
namespace GameCore::Player {
inline void Stats::IncrementNumProjectsAdvanced(ProjectTypes eProject) {
    const int index = static_cast<int>(eProject);
    if (index < 0) return;
    if (index >= static_cast<int>(m_aiNumProjectsAdvanced.get().size())) return;
    auto& count = m_aiNumProjectsAdvanced.edit()[static_cast<uint>(index)];
    count = static_cast<int>(static_cast<uint>(count) + 1);
}
}
namespace GameCore::Player {
inline int Stats::GetNumFleet() const {
    int count = 0;
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->GetDomain() != DomainTypes::DOMAIN_SEA) continue;
        if (!it->IsCombat() || it->IsDelayedDeath()) continue;
        if (it->GetMilitaryFormation() != MilitaryFormationTypes::CORPS_MILITARY_FORMATION) continue;
        ++count;
    }
    return count;
}
}
namespace GameCore::Player {
inline void Stats::OnPlayerBuiltWMD(GameCore::Player::Instance* builder, int count) {
    if (GetPlayer().GetID() == builder->GetID()) return;
    if (!GetPlayer().GetDiplomacy().HasMet(builder->GetID())) return;
    m_aKnownWMDCounts.edit()[static_cast<size_t>(builder->GetID())] += count;
}
}
