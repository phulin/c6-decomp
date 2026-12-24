#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/TPlotCoord2.inl"
#include "GameCore/PlotCoord.inl"
#include "Types/Vector.inl"
#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDFromPointer.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/LayerUnitIDVector.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "FixedPointT.inl"
#include "Localization/Functions.hpp"
#include "RecycledIDContainer.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.inl"

namespace GameCore::Rules::Placement {

static const uint CurrentVersion = 1;

// Linux XP2 RVA 0x2bef0f0
bool Instance::IsKindOf(uint type) const {
    if (type == 0xf3e6941e) return true;
    if (type) return false;
    return true;
}

// Linux XP2 RVA 0x2bef110
bool Instance::IsFinalKindOf(uint type) const { return type == 0xf3e6941e; }

} // namespace GameCore::Rules::Placement

namespace GameCore::Rules::Placement {

// Linux XP2 RVA 0x2bef1b0
void Instance::InitializePostLoad() {
    if (m_uiLastReadVersion) return;
    GameCore::Map::Instance& kMap = GameCore::Map::EditInstance();
    GameCore::Map::UnitContainer& kMapUnits = kMap.EditUnits();
    const int iFromLayerIndex = kMapUnits.GetLayerIDIndex(0);
    if (iFromLayerIndex < 0) return;
    const uint uiPlotCount = kMap.GetPlotCount();
    for (uint uiPlotIndex = 0; uiPlotIndex < uiPlotCount; ++uiPlotIndex) {
        const GameCore::PlotCoord kLocation = kMap.GetPlotXY(uiPlotIndex);
        const GameCore::Map::LayerUnitIDVector& kUnits =
            kMapUnits.GetUnitsByIndex(kLocation, iFromLayerIndex);
        if (kUnits.size() == 0) continue;
        GameCore::Map::LayerUnitIDVector kTempUnits(kUnits);
        for (GameCore::Player::ComponentID kUnitID : kTempUnits) {
            GameCore::Unit::Instance* pkUnit = GameCore::Unit::CManager::EditUnit(kUnitID);
            if (pkUnit) {
                const uint uiWantLayerID = GetDefaultMapLayer(pkUnit->GetType());
                if (uiWantLayerID == 3)
                    kMapUnits.ChangeUnitLayer(kUnitID, kLocation, 0, uiWantLayerID);
            }
        }
    }
}

// Linux XP2 RVA 0x2bef360
uint Instance::GetDefaultMapLayer(const GameCore::Unit::Instance* pkUnit) {
    if (!pkUnit) return 0;
    return GetDefaultMapLayer(pkUnit->GetType());
}

// Linux XP2 RVA 0x2bef3a0
uint Instance::GetDefaultMapLayer(GameCore::UnitTypes eType) {
    const uint hType = GameCore::Types::GetHash(eType);
    if (hType == 0xe2be9ece) return 1;
    if (hType == 0x2373daa6) return 2;
    if (GameCore::Types::GetIndex(eType) != static_cast<GameCore::UnitTypes>(-1) &&
        GameCore::Context::Globals::GetTags()->HasTag(hType, "CLASS_RELIGIOUS_ALL")) return 3;
    return 0;
}

// Linux XP2 RVA 0x2bef410
void Instance::AwardPostMoveBonuses(GameCore::Unit::Instance* pkInstance, const GameCore::PlotCoord& kWhere) {
    const GameCore::Map::Instance* pkMap = GameCore::Context::Globals::GetMap();
    int iNWDeferredCharges = pkInstance->GetReligion().GetNWDeferredCharges();
    if (iNWDeferredCharges <= 0) return;
    for (int i = 0; i < 6; ++i) {
        const GameCore::Map::Plot::Instance* pkAdjPlot =
            pkMap->GetAdjacentPlot(kWhere, static_cast<GameCore::DirectionTypes>(i));
        if (!pkAdjPlot || !pkAdjPlot->IsNaturalWonder()) continue;
        pkInstance->EditReligion().ChangeSpreadCharges(iNWDeferredCharges);
        pkInstance->EditReligion().ChangeNWDeferredCharges(-iNWDeferredCharges);
        iNWDeferredCharges = pkInstance->GetReligion().GetNWDeferredCharges();
    }
}

// Linux XP2 RVA 0x2bef4b0
void Instance::NotifyBarbarianApproach(GameCore::Unit::Instance* pkInstance, const GameCore::PlotCoord& kWhere) {
    if (!pkInstance->IsBarbarian()) return;
    int iTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const GameCore::Map::Instance& kMap = GameCore::Map::Get();
    const eastl::fixed_vector<GameCore::Player::Instance*, 64, true, eastl::allocator>& players =
        GameCore::Player::Manager::GetInstance().GetAlive();
    for (GameCore::Player::Instance* pkPlayer : players) {
        GameCore::Player::Cities& kPlayerCities = pkPlayer->EditCities();
        RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator pCity = kPlayerCities.Begin();
        do {
            if (kMap.GetPlotDistance(kWhere, pCity->GetLocation()) <= 2) {
                if (pCity->GetLastBarbarianInvasionTurn() != -1 &&
                    iTurn < pCity->GetLastBarbarianInvasionTurn() + 10) continue;
                pCity->SetLastBarbarianInvasionTurn(iTurn);
                Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_BARBARIANS_SIGHTED_MESSAGE");
                Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_BARBARIANS_SIGHTED_SUMMARY");
                szSummary.PushArgument(pCity->GetName());
                const GameCore::PlayerTypes eOwner = pCity->GetOwner();
                const GameCore::Reporting::Notification::Type kType(0x2a43004b);
                GameCore::Reporting::Notification::Send(eOwner, kType, kWhere, szMessage, szSummary);
            }
        } while (++pCity != kPlayerCities.End());
    }
}

// Linux XP2 RVA 0x2bef6d0
void Instance::EmbarkedStateChange(GameCore::Unit::Instance* pkInstance, bool, bool) {
    const FixedPointT<8> xExcessMovement = pkInstance->GetMovesRemaining() - FixedPointT<8>(pkInstance->GetMaxMoves());
    if (xExcessMovement > FixedPointT<8>(0)) pkInstance->ChangeMovesRemaining(-xExcessMovement);
}

// Linux XP2 RVA 0x2bef760
void Instance::ExecuteForcedUnitRebase(const GameCore::ObjectPairing::IDArray& kChildArray,
                                       const GameCore::PlotCoord kParentLocation) {
    const GameCore::Map::Instance* pkMap = GameCore::Context::Globals::GetMap();
    for (GameCore::ObjectPairing::IDArray::const_iterator it = kChildArray.begin(); it != kChildArray.end(); ++it) {
        if (it->GetType() == GameCore::Player::ComponentID::UNIT) {
            const GameCore::Player::ComponentID kChildID(it);
            GameCore::Unit::Instance* pkUnit = GameCore::Unit::CManager::EditUnit(kChildID);
            if (pkUnit && !GameCore::Unit::Manager::Edit().TryReBase(
                              pkUnit, pkMap->GetPlot(kParentLocation), true)) {
                Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_AIRCRAFT_BASE_OVERRUN_MESSAGE");
                Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_AIRCRAFT_BASE_OVERRUN_SUMMARY");
                szSummary << pkUnit->GetName();
                const GameCore::Reporting::Notification::Type kType(0xf9daff70);
                GameCore::Reporting::Notification::Send(pkUnit->GetOwner(), kType, kParentLocation, szMessage, szSummary);
                GameCore::Unit::Manager::Edit().Kill(pkUnit, true, static_cast<GameCore::PlayerTypes>(-1));
            }
        }
    }
}

// Linux XP2 RVA 0x2bef910
void Instance::ExecuteForcedUnitRebase(const GameCore::Player::ComponentID kID,
                                       const GameCore::PlotCoord kParentLocation) {
    GameCore::ObjectPairing::Manager& kPairingMgr = GameCore::ObjectPairing::Manager::GetInstance();
    const GameCore::ObjectPairing::IDArray kChildArray(kPairingMgr.GetChildren(kID));
    ExecuteForcedUnitRebase(kChildArray, kParentLocation);
}

// Linux XP2 RVA 0x2bef9a0
void Instance::ExecuteForcedUnitRebase(GameCore::Player::Instance* pkPlayer) {
    const GameCore::Map::Instance* pkMap = GameCore::Context::Globals::GetMap();
    GameCore::ObjectPairing::Manager& kPairingMgr = GameCore::ObjectPairing::Manager::GetInstance();
    GameCore::Player::Districts& kDistricts = pkPlayer->EditDistricts();
    const auto& kDistrictList = kDistricts.GetList();
    for (const GameCore::District::Instance& kPlayerDistrict : kDistrictList) {
        if (!kPlayerDistrict.IsComplete() || kPlayerDistrict.GetAirSlots() <= 0 || !kPlayerDistrict.GetCity()) continue;
        if (!kPlayerDistrict.IsPillaged()) {
            GameCore::Rules::Movement::Instance& movement = GameCore::Rules::Movement::Get();
            if (!movement.IsOccupiedByEnemy(kPlayerDistrict.GetOwner(), kPlayerDistrict.GetPlot()->GetIndex(), true))
                continue;
        }
        const GameCore::Player::DistrictID kDistrictID = kPlayerDistrict.GetComponentID();
        const GameCore::ObjectPairing::IDArray kChildArray(kPairingMgr.GetChildren(kDistrictID));
        ExecuteForcedUnitRebase(kChildArray, kPlayerDistrict.GetLocation());
    }
    const GameCore::Player::ImprovementPlotVec& ownedImprovements = pkPlayer->GetImprovements().GetImprovementPlots();
    for (const int& ownedImprovement : ownedImprovements) {
        const GameCore::Map::Plot::Instance* pkPlot = pkMap->GetPlot(ownedImprovement);
        if (!pkPlot) continue;
        const GameCore::Definition::Improvement* improvementDef =
            GameCore::Definitions::GetImprovementDefinitions().At(
                static_cast<uint>(pkPlot->GetImprovementType()));
        if (!improvementDef || improvementDef->GetAirSlots() <= 0) continue;
        if (!pkPlot->IsImprovementPillaged() && !pkPlayer->GetImprovements().IsOccupiedByEnemy(ownedImprovement)) continue;
        const GameCore::Player::ComponentID kImprovementID = pkPlot->GetImprovementID();
        if (kImprovementID != kPairingMgr.GetParent(kImprovementID)) {
            const GameCore::ObjectPairing::IDArray kChildArray(kPairingMgr.GetChildren(kImprovementID));
            ExecuteForcedUnitRebase(kChildArray, pkPlot->GetLocation());
        }
    }
}

} // namespace GameCore::Rules::Placement

namespace GameCore::Rules::Placement {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bef060
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Placement.cpp",
            55, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bef0e0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bef120
Instance::Instance() : m_uiLastReadVersion(0) {}

// Linux XP2 RVA 0x2bef150
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bef160
void Instance::Write(::Serialization::OStream& stream) {
    stream << GetID();
    stream << CurrentVersion;
}

// Linux XP2 RVA 0x2bef1a0
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bef330
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2bf10c0
uint Instance::GetID() const { return 0xf3e6941e; }

} // namespace GameCore::Rules::Placement

namespace GameCore::Rules::Placement {

// Linux XP2 RVA 0x2befcf0
void Instance::GetExpelFailedFunction(ExpelOptions* options) {
    if (options) options->ExpelFailedHandler = GetExpelFailedFunction(options->eReason);
}

// Linux XP2 RVA 0x2befd40
void Instance::InitializeToDefault(ExpelOptions* options, Player::Diplomacy::ExpelReason reason) {
    if (!options) return;
    options->Clear();
    options->eReason = reason;
    GetExpelFailedFunction(options);
}

// Linux XP2 RVA 0x2befdc0
void Instance::GetExpelPlayerTerritoryCheckFunction(ExpelOptions* options) {
    if (options) options->ExpelTerrioryCheckHandler = GetExpelPlayerTerritoryCheckFunction(options->eReason);
}

// Linux XP2 RVA 0x2befe50
void Instance::GetExpelCityTerritoryCheckFunction(ExpelOptions* options) {
    if (options) options->ExpelTerrioryCheckHandler = GetExpelCityTerritoryCheckFunction(options->eReason);
}

} // namespace GameCore::Rules::Placement

namespace GameCore::Rules::Placement {

// Linux XP2 RVA 0x2befcd0
ExpelOptions::ExpelFailedHandlerFunc Instance::GetExpelFailedFunction(Player::Diplomacy::ExpelReason) {
    return [](GameCore::Unit::Instance* pkUnit, GameCore::PlotCoord kLocation, ExpelOptions* pkOptions) {
        if (pkUnit && pkUnit->GetDomain() == GameCore::DomainTypes::DOMAIN_AIR) {
            Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_AIRCRAFT_BASE_OVERRUN_MESSAGE");
            Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_AIRCRAFT_BASE_OVERRUN_SUMMARY");
            szSummary << pkUnit->GetName();
            GameCore::Reporting::Notification::Send(pkUnit->GetOwner(),
                GameCore::Reporting::Notification::Type(0xf9daff70), kLocation, szMessage, szSummary);
        }
        return pkOptions ? pkOptions->eOnFailureAction : ExpelOptions::KILL_ON_FAILURE;
    };
}

// Linux XP2 RVA 0x2befd80
ExpelOptions::ExpelTerrioryCheckFunction Instance::GetExpelPlayerTerritoryCheckFunction(
    Player::Diplomacy::ExpelReason eReason) {
    if (eReason == Player::Diplomacy::ExpelReason::NONE ||
        eReason == Player::Diplomacy::ExpelReason::CULTURE_FLIP) return {};
    return [](ExpelOptions* pkOptions, const GameCore::Map::Plot::Instance* pkPlot,
              const GameCore::Unit::Instance* pkUnit, const GameCore::Definition::Unit* pkType) {
        if (!pkType) return true;
        if (pkType->IsSpy() || pkType->IsMakeTradeRoute() || pkUnit->GetMovementModifiers().IsEnterForeignLands())
            return false;
        const GameCore::PlayerTypes ePlotOwner = pkPlot->GetCityAttributes().GetPlayer();
        const GameCore::PlayerTypes eTerritoryPlayer = pkOptions->kExpeller.GetPlayer();
        if (ePlotOwner == eTerritoryPlayer && ePlotOwner != static_cast<GameCore::PlayerTypes>(-1)) {
            const GameCore::PlayerTypes eUnitOwner = pkUnit->GetOwner();
            if (eTerritoryPlayer == eUnitOwner) return false;
            if (pkOptions->kExpellee.GetPlayer() == static_cast<GameCore::PlayerTypes>(-1) ||
                pkOptions->kExpellee.GetPlayer() == eUnitOwner) {
                const auto& kPlayer = GameCore::Context::Globals::GetPlayer(eUnitOwner);
                const auto& kPlayerDiplomacy = kPlayer.GetDiplomacy();
                if (kPlayerDiplomacy.AreTeamsFriendly(ePlotOwner)) return false;
            }
        } else {
            return false;
        }
        return true;
    };
}

// Linux XP2 RVA 0x2befe10
ExpelOptions::ExpelTerrioryCheckFunction Instance::GetExpelCityTerritoryCheckFunction(
    Player::Diplomacy::ExpelReason eReason) {
    if (eReason == Player::Diplomacy::ExpelReason::NONE ||
        eReason == Player::Diplomacy::ExpelReason::CULTURE_FLIP) return {};
    return [](ExpelOptions* pkOptions, const GameCore::Map::Plot::Instance* pkPlot,
              const GameCore::Unit::Instance* pkUnit, const GameCore::Definition::Unit* pkType) {
        if (!pkType) return true;
        if (pkType->IsSpy() || pkType->IsMakeTradeRoute() || pkUnit->GetMovementModifiers().IsEnterForeignLands())
            return false;
        const GameCore::Player::ComponentID kCheckCityID(pkOptions->kExpeller);
        if (kCheckCityID.GetPlayer() != static_cast<GameCore::PlayerTypes>(-1) &&
            pkPlot->GetCityAttributes().GetOwningCity() == kCheckCityID) {
            const GameCore::PlayerTypes eUnitOwner = pkUnit->GetOwner();
            if (kCheckCityID.GetPlayer() == eUnitOwner) return false;
            if (pkOptions->kExpellee.GetPlayer() == static_cast<GameCore::PlayerTypes>(-1) ||
                pkOptions->kExpellee.GetPlayer() == eUnitOwner) {
                const auto& kPlayer = GameCore::Context::Globals::GetPlayer(eUnitOwner);
                const auto& kPlayerDiplomacy = kPlayer.GetDiplomacy();
                if (!kPlayerDiplomacy.AreTeamsFriendly(kCheckCityID.GetPlayer())) return true;
            } else {
                return true;
            }
        }
        return false;
    };
}

// Linux XP2 RVA 0x2befea0
void Instance::ExpelFromPlot(const GameCore::PlotCoord kLocation, ExpelOptions* pkOptions) {
    if (!kLocation.IsValid()) return;
    GameCore::Map::Instance& kMap = GameCore::Map::EditInstance();
    if (!kMap.GetPlot(kLocation)) return;
    const GameCore::Map::UnitLayers eWantLayer = pkOptions ? pkOptions->eMapLayer : GameCore::Map::UnitLayers::ANY_LAYER;
    std::function<bool(const GameCore::Map::Plot::Instance*, const GameCore::Unit::Instance*,
                       const GameCore::Definition::Unit*)> pCheckFunc;
    if (pkOptions && pkOptions->ExpelTerrioryCheckHandler) {
        pCheckFunc = [pkOptions](const GameCore::Map::Plot::Instance* pkPlot,
                                 const GameCore::Unit::Instance* pkUnit,
                                 const GameCore::Definition::Unit* pkType) {
            return pkOptions->ExpelTerrioryCheckHandler(pkOptions, pkPlot, pkUnit, pkType);
        };
    }
    const GameCore::Map::UnitContainer& kUnits = kMap.GetUnits();
    for (int iLayerIndex = 0; iLayerIndex < kUnits.GetLayerCount(); ++iLayerIndex) {
        if (eWantLayer != GameCore::Map::UnitLayers::ANY_LAYER &&
            kUnits.GetLayerIndexID(iLayerIndex) != static_cast<uint>(eWantLayer)) continue;
        GameCore::Map::ComponentIDFixedVector plotUnits = kMap.GetUnits().GetUnitsByIndex(kLocation, iLayerIndex);
        GameCore::Map::ComponentIDFixedVector pass2PlotUnits;
        GameCore::ObjectPairing::Manager& kPairingMgr = GameCore::ObjectPairing::Manager::GetInstance();
        for (GameCore::Player::ComponentID& unitId : plotUnits) {
            GameCore::Unit::Instance* pkUnit = GameCore::Unit::CManager::EditUnit(unitId);
            if (pkUnit && pkUnit->GetLocation() == kLocation) {
                if (!kPairingMgr.GetParent(pkUnit->GetComponentID()).IsValid()) {
                    if (pkUnit->GetDomain() != GameCore::DomainTypes::DOMAIN_AIR) {
                        GameCore::PlotCoord alternateLocation;
                        const auto kResult = GameCore::Unit::Placement::IsValidLocation(
                            pkUnit->GetFormation(), kLocation, 0x10, &alternateLocation,
                            0x7fffffff, pCheckFunc);
                        if (kResult == 2) {
                            GameCore::Unit::Placement::Set(pkUnit->EditFormation(), alternateLocation, 1, 0);
                            GameCore::Unit::Operations::Manager::Edit().Clear(pkUnit);
                            GameCore::Unit::Operations::Manager::Edit().SetActivityType(
                                pkUnit, GameCore::UnitActivityTypes::ACTIVITY_AWAKE);
                        } else if (kResult == 0 && pkOptions) {
                            ExpelOptions::FailureAction eAction;
                            if (pkOptions->ExpelFailedHandler) eAction = pkOptions->ExpelFailedHandler(pkUnit, kLocation, pkOptions);
                            else eAction = pkOptions->eOnFailureAction;
                            if (eAction == ExpelOptions::KILL_ON_FAILURE)
                                GameCore::Unit::Manager::Edit().Kill(pkUnit, true, static_cast<GameCore::PlayerTypes>(-1));
                        }
                    } else {
                        pass2PlotUnits.Add(unitId);
                    }
                } else {
                    pass2PlotUnits.Add(unitId);
                }
            }
        }
        for (GameCore::Player::ComponentID& unitId : pass2PlotUnits) {
            GameCore::Unit::Instance* pkUnit = GameCore::Unit::CManager::EditUnit(unitId);
            if (pkUnit && pkUnit->GetLocation() == kLocation) {
                if (pkUnit->GetDomain() == GameCore::DomainTypes::DOMAIN_AIR) {
                    if (GameCore::Unit::Placement::IsValidLocation(
                            pkUnit->GetFormation(), pkUnit->GetLocation(), 0, nullptr, 0x7fffffff, pCheckFunc) == 0) {
                        GameCore::Player::ComponentID kParentID = kPairingMgr.GetParent(pkUnit->GetComponentID());
                        const GameCore::Unit::Instance* pkParent = kParentID.GetType() == GameCore::Player::ComponentID::UNIT
                            ? GameCore::Unit::CManager::GetUnit(kParentID) : nullptr;
                        if (pkParent && pkParent->GetLocation().IsValid()) {
                            GameCore::Unit::Placement::Set(pkUnit->EditFormation(), pkParent->GetLocation(), 1, 0);
                            GameCore::Unit::Operations::Manager::Edit().Clear(pkUnit);
                            GameCore::Unit::Operations::Manager::Edit().SetActivityType(
                                pkUnit, GameCore::UnitActivityTypes::ACTIVITY_AWAKE);
                        } else if (!GameCore::Unit::Manager::Edit().TryReBase(pkUnit, pkUnit->GetPlot(), true) && pkOptions) {
                            ExpelOptions::FailureAction eAction;
                            if (pkOptions->ExpelFailedHandler) eAction = pkOptions->ExpelFailedHandler(pkUnit, kLocation, pkOptions);
                            else eAction = pkOptions->eOnFailureAction;
                            if (eAction == ExpelOptions::KILL_ON_FAILURE)
                                GameCore::Unit::Manager::Edit().Kill(pkUnit, true, static_cast<GameCore::PlayerTypes>(-1));
                        }
                    }
                } else {
                    GameCore::PlotCoord alternateLocation;
                    const auto kResult = GameCore::Unit::Placement::IsValidLocation(
                        pkUnit->GetFormation(), pkUnit->GetLocation(), 0x10, &alternateLocation,
                        0x7fffffff, pCheckFunc);
                    if (kResult == 2) {
                        GameCore::Unit::Placement::Set(pkUnit->EditFormation(), alternateLocation, 1, 0);
                        GameCore::Unit::Operations::Manager::Edit().Clear(pkUnit);
                        GameCore::Unit::Operations::Manager::Edit().SetActivityType(
                            pkUnit, GameCore::UnitActivityTypes::ACTIVITY_AWAKE);
                    } else if (kResult == 0 && pkOptions) {
                        ExpelOptions::FailureAction eAction;
                        if (pkOptions->ExpelFailedHandler) eAction = pkOptions->ExpelFailedHandler(pkUnit, kLocation, pkOptions);
                        else eAction = pkOptions->eOnFailureAction;
                        if (eAction == ExpelOptions::KILL_ON_FAILURE)
                            GameCore::Unit::Manager::Edit().Kill(pkUnit, true, static_cast<GameCore::PlayerTypes>(-1));
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2bf0620
void Instance::ExpelFromCity(ExpelOptions* pkOptions) {
    if (!pkOptions || !pkOptions->kExpeller.IsValid()) return;
    if (!pkOptions->ExpelTerrioryCheckHandler) GetExpelCityTerritoryCheckFunction(pkOptions);
    const GameCore::City::Instance* pkCity = GameCore::City::CManager::GetCity(pkOptions->kExpeller);
    if (!pkCity) return;
    const GameCore::Map::Instance& kMap = GameCore::Map::GetInstance();
    GameCore::Map::CityPlotArray kPlots;
    const GameCore::Map::CityPlots& kCityPlots = kMap.GetCityPlots();
    const GameCore::Player::CityID kCityID = pkCity->GetComponentID();
    kCityPlots.GetPurchasedPlots(kCityID, kPlots);
    if (kPlots.size()) {
        for (int iPlotIndex : kPlots) {
            ExpelFromPlot(kMap.GetPlotXY(iPlotIndex), pkOptions);
        }
    }
}

// Linux XP2 RVA 0x2bf0750
void Instance::ExpelFromCity(const GameCore::Player::CityID kCityID,
                             Player::Diplomacy::ExpelReason eReason) {
    ExpelOptions kExpelOptions;
    InitializeToDefault(&kExpelOptions, eReason);
    GetExpelCityTerritoryCheckFunction(&kExpelOptions);
    kExpelOptions.SetExpeller(GameCore::Player::ComponentID(kCityID));
    kExpelOptions.SetFailureAction(ExpelOptions::KILL_ON_FAILURE);
    ExpelFromCity(&kExpelOptions);
}

} // namespace GameCore::Rules::Placement
