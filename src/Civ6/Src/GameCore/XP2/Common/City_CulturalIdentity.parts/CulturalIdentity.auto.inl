#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.parts/CulturalIdentity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LoyaltyLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RebellionTag.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Lists.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Reconstruction/inc/AutoVariableBodies.hpp"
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
