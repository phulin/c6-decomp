#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Telemetry/src/Telemetry.parts/TagData.inl"
namespace GameCore::Boost {
inline void Manager::CheckGoldProfit(PlayerTypes ePlayer, const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(ePlayer);
    if (player.GetTreasury().GetLastIncome().AsInt() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
}
}
namespace GameCore::Boost {
inline void Manager::CheckGreatPersonCount(const GameCore::Unit::Instance* pkUnit,
                                    const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (player.GetStats().GetNumGreatPeopleEarned() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
}
}
namespace GameCore::Boost {
inline void Manager::CheckNumCities(const GameCore::District::Instance* district,
                             const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(district->GetOwner());
    if (static_cast<int>(player.GetCities().GetList().Size()) >= kBoost->GetNumItems())
        TriggerBoost(kBoost, &player);
}
}
namespace GameCore::Boost {
inline void Manager::CheckNumLandUnits(const GameCore::Unit::Instance* unit,
                                const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(unit->GetOwner());
    if (player.GetStats().GetNumLandUnits() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
}
}
namespace GameCore::Boost {
inline void Manager::CheckNumCorps(const GameCore::Unit::Instance* unit,
                            const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(unit->GetOwner());
    if (player.GetStats().GetNumCorps() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
}
}
namespace GameCore::Boost {
inline const Manager& Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Boost {
inline const Game::Instance& Manager::GetParent() const {
    return *static_cast<const Game::Instance*>(m_pkParent);
}
}
namespace GameCore::Boost {
inline Game::Instance& Manager::EditParent() {
    return *static_cast<Game::Instance*>(m_pkParent);
}
}
namespace GameCore::Boost {
inline void Manager::CheckCoastalCity(const GameCore::City::Instance* city, bool bCopiedCity,
                               const GameCore::Definition::BoostReference& kBoost) {
    if (bCopiedCity) return;
    auto& player = Context::Globals::GetPlayer(city->GetOwner());
    if (city->GetPlot()->IsCoastalLand(-1)) TriggerBoost(kBoost, &player);
}
}
namespace GameCore::Boost {
inline void Manager::CheckNumPolicies(GameCore::Player::Instance* player,
                               const GameCore::Definition::BoostReference& kBoost) {
    if (!player) return;
    if (player->GetCulture().GetNumPolicySlots() >= kBoost->GetNumItems()) TriggerBoost(kBoost, player);
}
}
namespace GameCore::Boost {
inline void Manager::CheckNumThemedBuildings(const GameCore::City::Instance* city, BuildingTypes,
                                      const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(city->GetOwner());
    if (player.GetStats().GetNumThemedBuildings() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
}
}
namespace GameCore::Boost {
inline void Manager::CheckNumWonders(const GameCore::City::Instance* city, BuildingTypes,
                              const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(city->GetOwner());
    if (player.GetStats().GetNumWonders() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
}
}
namespace GameCore::Boost {
inline void Manager::CheckNumCityStatesSuzerain(GameCore::Player::Instance* player,
                                         const GameCore::Definition::BoostReference& kBoost) {
    if (player && player->GetInfluence().CountTributaries() >= kBoost->GetNumItems()) TriggerBoost(kBoost, player);
}
}
namespace GameCore::Boost {
inline void Manager::CheckUniqueSpecialtyDistricts(PlayerTypes ePlayer,
                                            const GameCore::Definition::BoostReference& kBoost) {
    const int iNumRequired = kBoost->GetNumItems();
    auto& player = Context::Globals::GetPlayer(ePlayer);
    const int iUniqueNum = player.GetStats().GetNumUniqueDistrictsCompleted(true);
    if (iUniqueNum >= iNumRequired) TriggerBoost(kBoost, &player);
}
}
namespace GameCore::Boost {
inline void Manager::CheckNationalPark(PlayerTypes ePlayer, PlotCoord,
                                const GameCore::Definition::BoostReference& kBoost) {
    TriggerBoost(kBoost, &Context::Globals::GetPlayer(ePlayer));
}
}
namespace GameCore::Boost {
inline void Manager::CheckTurnNumber(const GameCore::Player::Instance* player,
                              const GameCore::Definition::BoostReference& kBoost) {
    const int iTurnRequired = kBoost->GetNumItems();
    const int iCurrentTurn = GetParent().GetCurrentGameTurn();
    if (iCurrentTurn >= iTurnRequired) TriggerBoost(kBoost, &Context::Globals::GetPlayer(player->GetID()));
}
}
namespace GameCore::Boost {
inline void Manager::OnCampDestroyed(ImprovementTypes camp, const GameCore::Unit::Instance* unit,
                              const GameCore::Definition::BoostReference& kBoost) {
    const auto barbarianCamp = Context::Globals::GetMap()->GetImprovementBuilder().GetBarbarianCampImprovement();
    if (camp != barbarianCamp) return;
    TriggerBoost(kBoost, &Context::Globals::GetPlayer(unit->GetOwner()));
}
}
namespace GameCore::Boost {
inline void Manager::OnCivsMet(GameCore::Player::Instance* first, GameCore::Player::Instance* second,
                        const GameCore::Definition::BoostReference& kBoost) {
    if (!first->IsMajor() || !second->IsMajor()) return;
    TriggerBoost(kBoost, first);
    TriggerBoost(kBoost, second);
}
}
namespace GameCore::Boost {
inline void Manager::OnResearchedTech(PlayerTypes player, TechTypes tech,
                               const GameCore::Definition::BoostReference& kBoost) {
    if (!kBoost->GetBoostingTechReference() || kBoost->GetBoostingTechReference()->GetCollectionIndex() != static_cast<uint32_t>(tech)) return;
    TriggerBoost(kBoost, &Context::Globals::GetPlayer(player));
}
}
namespace GameCore::Boost {
inline void Manager::OnCulturvatedCivic(PlayerTypes player, CivicTypes civic,
                                 const GameCore::Definition::BoostReference& kBoost) {
    if (!kBoost->GetBoostingCivicReference() || kBoost->GetBoostingCivicReference()->GetCollectionIndex() != static_cast<uint32_t>(civic)) return;
    TriggerBoost(kBoost, &Context::Globals::GetPlayer(player));
}
}
namespace GameCore::Boost {
inline void Manager::TriggerFromPlayer(PlayerTypes ePlayer, const GameCore::Definition::BoostReference& kBoost) {
    TriggerBoost(kBoost, &Context::Globals::GetPlayer(ePlayer));
}
}
namespace GameCore::Boost {
inline void Manager::TriggerFromPlot(const GameCore::Map::Plot::Instance* plot,
                              const GameCore::Definition::BoostReference& kBoost) {
    if (plot->GetOwner() == PlayerTypes(-1)) return;
    TriggerBoost(kBoost, &Context::Globals::GetPlayer(plot->GetOwner()));
}
}
namespace GameCore::Boost {
inline void Manager::TriggerFromUnit(const GameCore::Unit::Instance* unit,
                              const GameCore::Definition::BoostReference& kBoost) {
    TriggerBoost(kBoost, &Context::Globals::GetPlayer(unit->GetOwner()));
}
}
namespace GameCore::Boost {
inline void Manager::OnArtifactExtracted(GameCore::Unit::Instance* unit,
                                  const GameCore::Definition::BoostReference& kBoost) {
    TriggerBoost(kBoost, &Context::Globals::GetPlayer(unit->GetOwner()));
}
}
namespace GameCore::Boost {
inline void Manager::OnHaveMajorityReligion(GameCore::City::Instance* city, ReligionTypes,
                                     const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(city->GetOwner());
    if (player.GetReligion().GetReligionInMajorityOfCities() != ReligionTypes(-1)) TriggerBoost(kBoost, &player);
}
}
namespace GameCore::Boost {
inline void Manager::OnContinentDiscovered(PlayerTypes player, ContinentTypes,
                                    const GameCore::Definition::BoostReference& kBoost) {
    auto& current = Context::Globals::EditPlayer(player);
    if (current.HasFoundAnyNewContinent()) TriggerBoost(kBoost, &current);
}
}
