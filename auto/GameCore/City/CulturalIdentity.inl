#pragma once
#include "GameCore/City/CulturalIdentity.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CulturalIdentity.inl"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/Instance.inl"
namespace GameCore::City {
inline const GameCore::City::Instance & CulturalIdentity::GetCity() const {
    return *m_pCity;
}
}
namespace GameCore::City {
inline GameCore::FixedPoint CulturalIdentity::GetLoyalty() const {
    return m_xLoyalty.get();
}
}
namespace GameCore::City {
inline GameCore::FixedPoint CulturalIdentity::GetLastLoyaltyChnage() const {
    return m_xLastLoyaltyChange.get();
}
}
namespace GameCore::City {
inline GameCore::FixedPoint CulturalIdentity::GetExtraIdentityPerTurnPerCitizen() const {
    return m_xExtraIdentityPerTurnPerCitizen.get();
}
}
namespace GameCore::City {
inline GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromModifiers() const {
    return m_xIdentityPerTurnFromModifiers.get();
}
}
namespace GameCore::City {
inline GameCore::PlayerTypes CulturalIdentity::GetMartialLawTarget() const {
    return m_eMartialLawTarget.get();
}
}
namespace GameCore::City {
inline GameCore::PlayerTypes CulturalIdentity::GetTransferPlayer() const {
    return m_eTransferTo.get();
}
}
namespace GameCore::City {
inline const GameCore::IdentityConversionOutcome CulturalIdentity::GetConversionOutcome() const {
    return m_eConversionOutcome;
}
}
namespace GameCore::City {
inline const int CulturalIdentity::GetTurnsToConversion() const {
    return m_iTurnsToConversion;
}
}
namespace GameCore::City {
inline bool CulturalIdentity::HasBeenRejectedByPlayer(GameCore::PlayerTypes ePlayer) const {
    const auto it = eastl::find_if(m_aIdentitiesPresent.get().begin(), m_aIdentitiesPresent.get().end(),
        [ePlayer](const PlayerIdentityPresence& identity) {
        return identity.ePlayer == ePlayer;
    });
    return it && it != m_aIdentitiesPresent.get().end() && it->bRejectedCity;
}
}
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "c6elems.hpp"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Context/Logging.inl"
#include "FixedPointT.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "AutoVariable/Functions.hpp"
#include "String/BasicT.hpp"
#include "GameCore/City/CityIdentityPressure.hpp"
#include "GameCore/City/PlayerTotalIdentityPressure.hpp"
#include "GameCore/City/GovernorIdentityPressure.hpp"
#include "GameCore/City/GreatWorkIdentityPressure.hpp"
#include "GameCore/City/WonderIdentityPressure.hpp"
#include "GameCore/City/PlayerTotalIdentityPressureList.hpp"
#include "GameCore/City/InstanceLiberator.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Trade.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/AI/GrandStrategicUnitProduction.inl"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/Definition/DefinitionCollection.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Project_XP1.hpp"
#include "GameCore/Definition/Unit_RebellionTag.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Initializer.hpp"
#include "GameCore/Player/IDList.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "AutoVariableBodies.hpp"
namespace GameCore::City {
inline bool CulturalIdentity::IsMartialLaw() const {
    return GetMartialLawTarget() != PlayerTypes::NO_PLAYER;
}
}
namespace GameCore::City {
inline GameCore::FixedPoint CulturalIdentity::GetIdentityPressureFromModifiers(GameCore::PlayerTypes eToPlayer) const {
    return eToPlayer == PlayerTypes::NO_PLAYER ? FixedPoint(0) : m_xIdentityPressureFromModifiers.get();
}
}
namespace GameCore::City {
inline void CulturalIdentity::EndMartialLaw() {
    m_eMartialLawTarget = PlayerTypes::NO_PLAYER;
}
}
namespace GameCore::City {
inline void CulturalIdentity::Uninitialize() {
    m_eTransferTo = PlayerTypes(-1);
    m_eMartialLawTarget = PlayerTypes(-1);
    m_eLoyaltyLevel = LoyaltyLevels(-1);
}
}
namespace GameCore::City {
inline GameCore::FixedPoint CulturalIdentity::GetIdentityPressureFromAges(GameCore::PlayerTypes eToPlayer) const {
    if (eToPlayer != PlayerTypes::NO_PLAYER && m_xIdentityPressureFromAges.get() > FixedPoint(0))
        return m_xIdentityPressureFromAges.get();
    return FixedPoint(0);
}
}
namespace GameCore::City {
inline GameCore::FixedPoint CulturalIdentity::GetLoyaltyPerTurnFromIdentityPressureRatio(
    GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation,
    GameCore::PlayerTypes eCityLiberator, GameCore::City::CityIdentityPressureList* pkSourcesList,
    bool assumeCityConquered, bool absoluteAmount) {
    if (eCityPlayer == PlayerTypes::NO_PLAYER) return FixedPoint(0);
    FixedPoint xMyPressure(0);
    FixedPoint xForeignPressure(0);
    const GameCore::Map::Instance* pkMap = Context::Globals::GetMap();
    if (pkMap && kCityLocation.IsValid()) {
        pkMap->IterateNeighbors(kCityLocation,
            Context::Globals::GetParameters()->CITIZEN_IDENTITY_PRESSURE_RADIUS_CUTOFF(),
            // Linux XP2 RVA 0x2878190
            [eCityPlayer, kCityLocation, eCityLiberator,
             &xMyPressure, &xForeignPressure, pkSourcesList, assumeCityConquered](
                const GameCore::Map::Plot::Instance* pkPlot) {
                if (!pkPlot) return;
                const GameCore::City::Instance* pkSourceCity =
                    GameCore::City::CManager::GetCityAt(pkPlot->GetLocation());
                if (pkSourceCity) {
                    GameCore::PlayerTypes ePlotCityOwner = pkSourceCity->GetOwner();
                    if (assumeCityConquered && pkPlot->GetLocation() == kCityLocation)
                        ePlotCityOwner = eCityPlayer;
                    const GameCore::Player::Instance& kAffectedPlayer =
                        Context::Globals::GetPlayer(ePlotCityOwner);
                    bool bCityRejectedByPlotCityOwner = false;
                    if (const GameCore::City::Instance* pkCity =
                            GameCore::City::CManager::GetCityAt(kCityLocation)) {
                        bCityRejectedByPlotCityOwner =
                            pkCity->GetCulturalIdentity().HasBeenRejectedByPlayer(ePlotCityOwner);
                    }
                    if (CanIgnoreIdentityPressureFromPlayer(eCityPlayer, ePlotCityOwner) ||
                        ePlotCityOwner == eCityLiberator || bCityRejectedByPlotCityOwner) return;
                    const bool bPlotCityIsSamePlayer = ePlotCityOwner == eCityPlayer;
                    const bool bPlotCityIsTeammate = !bPlotCityIsSamePlayer &&
                        GameCore::Rules::Players::Get().AreOnSameTeam(ePlotCityOwner, eCityPlayer);
                    const bool bPlotCityIsMetOtherMajorPlayer = ePlotCityOwner != eCityPlayer &&
                        kAffectedPlayer.GetDiplomacy().HasMet(eCityPlayer) && kAffectedPlayer.IsMajor();
                    if (bPlotCityIsTeammate ||
                        (!bPlotCityIsSamePlayer && !bPlotCityIsMetOtherMajorPlayer &&
                         !kAffectedPlayer.IsFreeCities())) return;
                    GameCore::City::CityIdentityPressure kPlotCityIdentityPressure;
                    kPlotCityIdentityPressure.kCityID = pkSourceCity->GetComponentID();
                    kPlotCityIdentityPressure.xIdentityPressureFromOwnership =
                        pkSourceCity->GetCulturalIdentity().GetIdentityPressureFromOwnership(eCityPlayer);
                    if (!bPlotCityIsSamePlayer && kAffectedPlayer.IsFreeCities()) {
                        const GameCore::Player::Instance& kCityPlayer =
                            Context::Globals::GetPlayer(eCityPlayer);
                        if (kCityPlayer.IsMajor()) {
                            const GameCore::Definition::Difficulty* pDifficultyDef =
                                GameCore::Definitions::GetDifficultyDefinitions().At(
                                    static_cast<unsigned int>(kCityPlayer.GetHandicap()));
                            if (pDifficultyDef) {
                                kPlotCityIdentityPressure.xIdentityPressureFromPopulation =
                                    pkSourceCity->GetCulturalIdentity()
                                        .GetIdentityPressureFromPopulation(eCityPlayer, kCityLocation) *
                                    FixedPoint(static_cast<float>(
                                        pDifficultyDef->GetProperty(0xdaee0b65u)));
                            }
                        }
                    } else {
                        kPlotCityIdentityPressure.xIdentityPressureFromPopulation =
                            pkSourceCity->GetCulturalIdentity()
                                .GetIdentityPressureFromPopulation(eCityPlayer, kCityLocation);
                    }
                    kPlotCityIdentityPressure.xIdentityPressureFromAges =
                        pkSourceCity->GetCulturalIdentity().GetIdentityPressureFromAges(eCityPlayer);
                    kPlotCityIdentityPressure.xIdentityPressureFromModifiers =
                        pkSourceCity->GetCulturalIdentity().GetIdentityPressureFromModifiers(eCityPlayer);
                    if (bPlotCityIsSamePlayer)
                        xMyPressure += kPlotCityIdentityPressure.GetIdentityPressureTotal();
                    else
                        xForeignPressure += kPlotCityIdentityPressure.GetIdentityPressureTotal();
                    if (pkSourcesList) pkSourcesList->push_back(kPlotCityIdentityPressure);
                } else {
                    if (pkPlot->GetLocation() == kCityLocation) {
                        const GameCore::Player::Instance& kCityPlayer =
                            Context::Globals::GetPlayer(eCityPlayer);
                        GameCore::City::Instance*const pkCityPlayerCapital =
                            kCityPlayer.GetCities().GetCapitalCity();
                        const GameCore::Configuration::Game::Instance*const pkConfig =
                            Context::Globals::GetConfiguration();
                        int iAssumedStartingCitizens = 0;
                        if (pkConfig) {
                            iAssumedStartingCitizens = pkCityPlayerCapital
                                ? GameCore::Player::Initializer::GetStartingOtherPopulation(*pkConfig)
                                : GameCore::Player::Initializer::GetStartingCapitalPopulation(*pkConfig);
                        }
                        const GameCore::ContinentTypes eCityContinent = pkPlot->GetContinentType();
                        const GameCore::ContinentTypes eHomeContinent = kCityPlayer.GetCities().GetHomeContinent();
                        if (eHomeContinent != GameCore::ContinentTypes(-1) &&
                            eCityContinent != GameCore::ContinentTypes(-1) && eCityContinent != eHomeContinent) {
                            iAssumedStartingCitizens +=
                                kCityPlayer.GetCities().GetExtraStartingPopulationOffHomeContinent();
                        }
                        FixedPoint xIdentityPerCitizen(
                            Context::Globals::GetParameters()->CITIZEN_IDENTITY_PRESSURE_BASE());
                        if (pkCityPlayerCapital) {
                            xIdentityPerCitizen += pkCityPlayerCapital->GetCulturalIdentity()
                                .GetIdentityPressureFromModifiers(eCityPlayer);
                        } else {
                            xIdentityPerCitizen =
                                Context::Globals::GetParameters()->CITIZEN_IDENTITY_PRESSURE_CAPITAL();
                        }
                        xMyPressure += xIdentityPerCitizen * FixedPoint(iAssumedStartingCitizens);
                    }
                }
            });
    }
    if (absoluteAmount) return xMyPressure - xForeignPressure;
    FixedPoint xLoyaltyPerTurn(0);
    if (xMyPressure != FixedPoint(0) || xForeignPressure != FixedPoint(0)) {
        const FixedPoint xLoyaltyMax(
            Context::Globals::GetParameters()->LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_LOYALTY());
        const FixedPoint xLoyaltyNeutral(
            Context::Globals::GetParameters()->LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_NEUTRAL_LOYALTY());
        const FixedPoint xRatioMax(static_cast<float>(
            Context::Globals::GetParameters()->LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_RATIO()));
        const FixedPoint xRatioNeutral(static_cast<float>(
            Context::Globals::GetParameters()->LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_NEUTRAL_RATIO()));
        if (xMyPressure == FixedPoint(0)) {
            xLoyaltyPerTurn = -xLoyaltyMax;
        } else if (xForeignPressure == FixedPoint(0)) {
            xLoyaltyPerTurn = xLoyaltyMax;
        } else if (xRatioMax != xRatioNeutral) {
            const FixedPoint xDominant = xMyPressure > xForeignPressure ? xMyPressure : xForeignPressure;
            const FixedPoint xSubordinate = xMyPressure < xForeignPressure ? xMyPressure : xForeignPressure;
            FixedPoint xRatio = xDominant / xSubordinate;
            xRatio = (xRatio > xRatioNeutral ? xRatio : xRatioNeutral) < xRatioMax
                ? (xRatio > xRatioNeutral ? xRatio : xRatioNeutral) : xRatioMax;
            const FixedPoint xLinearInterpolateFactor =
                (xRatio - xRatioNeutral) / (xRatioMax - xRatioNeutral);
            xLoyaltyPerTurn = xLoyaltyNeutral + xLinearInterpolateFactor * (xLoyaltyMax - xLoyaltyNeutral);
            xLoyaltyPerTurn = (xLoyaltyPerTurn > xLoyaltyNeutral ? xLoyaltyPerTurn : xLoyaltyNeutral) < xLoyaltyMax
                ? (xLoyaltyPerTurn > xLoyaltyNeutral ? xLoyaltyPerTurn : xLoyaltyNeutral) : xLoyaltyMax;
            if (xForeignPressure > xMyPressure) xLoyaltyPerTurn *= FixedPoint(-1);
        }
    }
    return xLoyaltyPerTurn;
}
}
namespace GameCore::City {
inline GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromNearbyWonders(
    GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation,
    GameCore::PlayerTypes eIdentityPlayer, GameCore::PlayerTypes eCityLiberator,
    GameCore::City::WonderIdentityPressureList* pkSourcesList) {
    if (pkSourcesList) pkSourcesList->clear();
    if (eCityPlayer == PlayerTypes::NO_PLAYER) return FixedPoint(0);
    const GameCore::Map::Instance* pkMap = Context::Globals::GetMap();
    [[maybe_unused]] const GameCore::City::Instance* pkCity = GameCore::City::CManager::GetCityAt(kCityLocation);
    const auto calculate = [pkMap, eCityPlayer, kCityLocation, eCityLiberator, pkSourcesList](
                               GameCore::PlayerTypes ePlayer) {
        FixedPoint xIdentityPerTurn(0);
        if (CanIgnoreIdentityPressureFromPlayer(eCityPlayer, ePlayer) || ePlayer == eCityLiberator)
            return xIdentityPerTurn;
        const GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(ePlayer);
        if (!kPlayer.IsMajor() ||
            (ePlayer != eCityPlayer &&
             !kPlayer.GetDiplomacy().HasMet(eCityPlayer))) return xIdentityPerTurn;
        const GameCore::Player::CulturalIdentity& kPlayerCulturalIdentity = kPlayer.GetCulturalIdentity();
        const FixedPoint xDomesticWonderIdentity =
            kPlayerCulturalIdentity.GetDomesticIdentityPerTurnFromNearbyWonders();
        const FixedPoint xForeignWonderIdentity =
            kPlayerCulturalIdentity.GetForeignIdentityPerTurnFromNearbyWonders();
        if ((ePlayer == eCityPlayer && xDomesticWonderIdentity != FixedPoint(0)) ||
            (ePlayer != eCityPlayer && xForeignWonderIdentity != FixedPoint(0))) {
            const GameCore::Player::Cities& kCityList = kPlayer.GetCities();
            for (const GameCore::City::Instance& kCity : kCityList) {
                const GameCore::PlotCoord kCoord = kCity.GetLocation();
                if (kCoord != kCityLocation) {
                    if (pkMap->GetPlotDistance(kCoord, kCityLocation) <=
                        Context::Globals::GetParameters()->CITIZEN_IDENTITY_WONDER_RADIUS_CUTOFF()) {
                        const bool bCityRejectedByWonderOwner =
                            kCity.GetCulturalIdentity().HasBeenRejectedByPlayer(ePlayer);
                        bool bTeammateGreatWork = false;
                        if (ePlayer != eCityPlayer) {
                            bTeammateGreatWork =
                                GameCore::Rules::Players::Get().AreOnSameTeam(eCityPlayer, ePlayer);
                        }
                        if (!bCityRejectedByWonderOwner && !bTeammateGreatWork) {
                            const int iNumWonders = static_cast<int>(kCity.GetBuildings().GetNumWonders());
                            if (iNumWonders > 0) {
                                GameCore::City::WonderIdentityPressure kPlotWonderIdentityPressure;
                                kPlotWonderIdentityPressure.kCityID = kCity.GetComponentID();
                                kPlotWonderIdentityPressure.eWonderOwner = ePlayer;
                                if (ePlayer == eCityPlayer) {
                                    kPlotWonderIdentityPressure.xIdentityPressureFromWonder =
                                        xDomesticWonderIdentity * FixedPoint(iNumWonders);
                                } else {
                                    kPlotWonderIdentityPressure.xIdentityPressureFromWonder =
                                        xForeignWonderIdentity * FixedPoint(iNumWonders);
                                }
                                if (pkSourcesList) pkSourcesList->push_back(kPlotWonderIdentityPressure);
                                xIdentityPerTurn +=
                                    kPlotWonderIdentityPressure.xIdentityPressureFromWonder;
                            }
                        }
                    }
                }
            }
        }
        return xIdentityPerTurn;
    };
    FixedPoint xIdentityPerTurn(0);
    if (eIdentityPlayer != PlayerTypes::NO_PLAYER) {
        xIdentityPerTurn += calculate(eIdentityPlayer);
    } else {
        for (GameCore::PlayerTypes ePlayer : Context::Globals::GetPlayerManager().GetAliveIDs())
            xIdentityPerTurn += calculate(ePlayer);
    }
    return xIdentityPerTurn;
}
}
namespace GameCore::City {
inline GameCore::FixedPoint CulturalIdentity::GetAccumulatedIdentity(GameCore::PlayerTypes ePlayer) const {
    if (!Context::Globals::GetPlayer(GetCity().GetOwner()).IsFreeCities()) return FixedPoint(0);
    const auto it = eastl::find_if(m_aIdentitiesPresent.get().begin(), m_aIdentitiesPresent.get().end(),
        [ePlayer](const PlayerIdentityPresence& identity) {
        return identity.ePlayer == ePlayer;
    });
    if (it && it != m_aIdentitiesPresent.get().end()) return it->xIdentityTotal;
    return FixedPoint(0);
}
}
