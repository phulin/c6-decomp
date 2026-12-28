#include "GameCore/Game/GlobalParametersGoodyHut.inl"
#include "c6elems.hpp"
#include "GameCore/Game/GrievanceLogItem.hpp"
#include "GameCore/Player/CityResource.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Definition/GoodyHutSubType.inl"
#include "GameCore/Definition/GoodyHut.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FixedPointT.inl"
#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/GoodyHutSubType_XP2.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Improvement.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "GameCore/Player/ComponentIDFromPointer.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Initializer.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Era/Shared/Instance.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/DatabaseUtility.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "fastdelegate/MakeDelegate.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "au/GameCore/Player/Goody_Hut.cpp.h"

#include <cstring>
#include <memory>
#include <vector>

// GetNewType (0x2b06390) uses the goody collection without exception cleanup.
template GameCore::Definition::GoodyHut* const& std::vector<GameCore::Definition::GoodyHut*>::operator[](size_t) const;
// Updating the player count at 0x2b0684e can still unwind both weighted vectors.
extern template int& Types::Vector<int, Types::LinearAlloc::Default<1, 0>>::operator[](size_t);

namespace GameCore {
extern YieldTypes YIELD_FAITH;
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b061d0
Goody_Hut::Goody_Hut(GameCore::Player::Instance * pkParent)
    : m_syncArchive(*this, "PlayerGoodyHut", AutoVariable::GetSyncManager()),
      m_pkParent(pkParent),
      m_aiPlayerGoodies("m_aiPlayerGoodies", m_syncArchive) {}


} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b06380
void Goody_Hut::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x2b06320
void Goody_Hut::Reset() {
    m_applyingGoody = false;
    m_aiPlayerGoodies.edit().clear();
    m_aiPlayerGoodies.edit().resize(Definitions::GetGoodyHutDefinitions().GetCount(), 0);
}

// Linux XP2 RVA 0x2b062b0
void Goody_Hut::Initialize(GameCore::Player::Instance * pkPlayer) {
    m_pkParent = pkPlayer;
    if (pkPlayer->IsParticipant()) {
        const ComponentID id(pkPlayer->GetID(), 0, ComponentID::PLAYER_GOODYHUT);
        m_syncArchive.SetID(id.GetBits());
    } else {
        m_syncArchive.SetID(UINT32_MAX);
    }
    Reset();
}

// Linux XP2 RVA 0x2b06390
GameCore::Definition::GoodyHutSubTypeReference Goody_Hut::GetNewType(
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot,
    GameCore::ImprovementTypes goodyHutType) {
    int iNumGoodies = Definitions::GetGoodyHutDefinitions().GetCount();
    const GameCore::Definition::GoodyHutCollection & kGoodyTypes = Definitions::GetGoodyHutDefinitions();
    const GameCore::Definition::ImprovementCollection & kImprovementTypes = Definitions::GetImprovementDefinitions();
    GameCore::Random::RandomNumberDelegate rndFcn = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
    GameCore::Utilities::WeightedVector<int, 20> aHuts;

    for (int iI = 0; iI < iNumGoodies; ++iI) {
        if (kGoodyTypes.At(iI)->GetImprovementReference() != nullptr &&
            kGoodyTypes.At(iI)->GetImprovementReference()->GetCollectionIndex() !=
                static_cast<unsigned int>(goodyHutType)) {
            continue;
        }

        FixedPointT<8> xWeight = FixedPointT<8>(iNumGoodies) *
            FixedPointT<8>(kGoodyTypes.At(iI)->GetWeight());
        int iValid = 0;
        int iNumSubGoodies = kGoodyTypes.At(iI)->GetSubTypeGoodyHutCollection().GetCount();
        for (int iJ = 0; iJ < iNumSubGoodies; ++iJ) {
            int iSubWeight = kGoodyTypes.At(iI)->GetSubTypeGoodyHutCollection().At(iJ)->GetWeight();
            const GameCore::Definition::GoodyHutSubTypeReference & kSubType =
                kGoodyTypes.At(iI)->GetSubTypeGoodyHutCollection().At(iJ);
            if (iSubWeight > 0 && kSubType != nullptr && IsValid(kSubType, pkUnit, pkPlot)) {
                ++iValid;
            }
        }

        if (xWeight > FixedPointT<8>(0) && iValid > 0) {
            for (int iJ = 0; iJ < m_aiPlayerGoodies.get()[iI]; ++iJ) {
                if (xWeight < FixedPointT<8>(2)) {
                    xWeight = 1;
                } else {
                    xWeight = xWeight / FixedPointT<8>(2);
                }
            }
            aHuts.push_back(iI, xWeight.Round());
        }
    }

    if (aHuts.size() > 0) {
        int iChoice = aHuts.ChooseByWeight(&rndFcn, "Choosing a Goody Hut Type");
        if (kGoodyTypes.At(iChoice)->GetSubTypeGoodyHutCollection().GetCount() > 0) {
            GameCore::Utilities::WeightedVector<int, 20> aSubTypes;
            int iNumSubTypes = kGoodyTypes.At(iChoice)->GetSubTypeGoodyHutCollection().GetCount();
            for (int iI = 0; iI < iNumSubTypes; ++iI) {
                int iWeight = kGoodyTypes.At(iChoice)->GetSubTypeGoodyHutCollection().At(iI)->GetWeight();
                const GameCore::Definition::GoodyHutSubTypeReference & kSubType =
                    kGoodyTypes.At(iChoice)->GetSubTypeGoodyHutCollection().At(iI);
                if (iWeight > 0 && kSubType != nullptr && IsValid(kSubType, pkUnit, pkPlot)) {
                    aSubTypes.push_back(iI, iWeight);
                }
            }

            if (aSubTypes.size() > 0) {
                int iSubChoice = aSubTypes.ChooseByWeight(&rndFcn, "Choosing a Sub Type");
                const GameCore::Definition::GoodyHutSubTypeReference & kSubType =
                    kGoodyTypes.At(iChoice)->GetSubTypeGoodyHutCollection().At(iSubChoice);
                int iPreviousGoodies = m_aiPlayerGoodies.get()[iChoice];
                int & iPlayerGoodies = m_aiPlayerGoodies.edit()[iChoice];
                iPlayerGoodies = iPreviousGoodies + 1;
                return kSubType;
            }
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2b068e0
bool Goody_Hut::IsValid(const GameCore::Definition::GoodyHutSubTypeReference & kSubType,
                        GameCore::Unit::Instance * pkUnit,
                        const GameCore::Map::Plot::Instance * pkPlot) {
    if (pkUnit) {
        GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(pkUnit->GetOwner());
        GameCore::Game::Instance * pGame = Context::Globals::GetGame();
        const GameCore::Configuration::Game::Instance * const pconfig = Context::Globals::GetConfiguration();
        bool bIgnore = Initializer::GetIgnoreGoodyHutTurn(*pconfig);

        if (!bIgnore && kSubType->GetTurn() > 0 &&
            pGame->GetCurrentGameTurn() < Rules::Economic::Get().AdjustForGameSpeed(kSubType->GetTurn())) {
            return false;
        }
        if (kSubType->IsMinOneCity() && kPlayer.GetStats().GetNumCities() <= 0) return false;
        if (kSubType->IsUpgradeUnit() &&
            !Rules::Units::Get().CanUpgradeUnitWithGoodyHut(pkUnit)) return false;
        if (kSubType->IsExperience() && !pkUnit->GetExperience().CanEarnExperience(nullptr)) return false;

        int iMax = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        if (kSubType->GetHeal() > 0 && pkUnit->GetDamage() < iMax / kSubType->GetHeal()) return false;

        GameCore::PlotCoord kLocation = pkUnit->GetLocation();
        GameCore::BuildingTypes eNearestBuilding;
        int iNearestSlot;
        if (kSubType->IsRelic() &&
            !m_pkParent->GetReligion().GetNearestRelicSlot(kLocation, eNearestBuilding, iNearestSlot)) return false;
        if (kSubType->IsTrader()) {
            int routesAllowed = m_pkParent->GetTrade().GetOutgoingRouteCapacity();
            int routesUsed = GameCore::Trade::Manager::Get().CountOutgoingRoutes(m_pkParent->GetID());
            if (routesAllowed <= routesUsed) return false;
        }

        const auto * const pkGoodyXP2Info = Definitions::GetGoodyHutSubType_XP2Definitions().Find(
            kSubType->GetSubTypeGoodyHutHash());
        if (pkGoodyXP2Info) {
            if (pkGoodyXP2Info->IsCityState()) {
                bool bMetCityState = false;
                for (const GameCore::PlayerTypes & player : Player::Manager::GetInstance().GetAliveMinorIDs()) {
                    if (kPlayer.GetDiplomacy().HasMet(player)) {
                        bMetCityState = true;
                        break;
                    }
                }
                if (!bMetCityState) return false;
            }
            if (pkGoodyXP2Info->IsStrategicResources()) {
                const GameCore::Definition::ResourceCollection & kResources = Definitions::GetResourceDefinitions();
                bool bValidResource = false;
                for (GameCore::Definition::Resource * kRes : kResources) {
                    if (kRes->GetResourceClassTypeHash() != Utilities::MakeHash("RESOURCECLASS_STRATEGIC")) continue;
                    GameCore::ResourceTypes eResource =
                        static_cast<GameCore::ResourceTypes>(kRes->GetCollectionIndex());
                    if (!kPlayer.GetResources().IsResourceVisible(eResource)) continue;
                    int iCap = kPlayer.GetResources().GetResourceStockpileCap(eResource);
                    if (kPlayer.GetResources().GetResourceAmount(
                            eResource, static_cast<GameCore::ResourceOwnershipTypes>(0), true) < iCap) {
                        bValidResource = true;
                    }
                }
                if (!bValidResource) return false;
            }
        }
        return true;
    }

    if (pkPlot) {
        if (pkPlot->GetOwner() == GameCore::PlayerTypes(-1)) return false;
        GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(pkPlot->GetOwner());
        GameCore::Game::Instance * pGame = Context::Globals::GetGame();
        const GameCore::Configuration::Game::Instance * const pconfig = Context::Globals::GetConfiguration();
        bool bIgnore = Initializer::GetIgnoreGoodyHutTurn(*pconfig);
        if (kSubType->IsRequiresUnit()) return false;
        if (!bIgnore && kSubType->GetTurn() > 0 &&
            pGame->GetCurrentGameTurn() < Rules::Economic::Get().AdjustForGameSpeed(kSubType->GetTurn())) return false;
        if (kSubType->IsMinOneCity() && kPlayer.GetStats().GetNumCities() <= 0) return false;
        GameCore::PlotCoord kLocation = pkPlot->GetLocation();
        GameCore::BuildingTypes eNearestBuilding;
        int iNearestSlot;
        if (kSubType->IsRelic() &&
            !m_pkParent->GetReligion().GetNearestRelicSlot(kLocation, eNearestBuilding, iNearestSlot)) return false;
        if (kSubType->IsTrader()) {
            int routesAllowed = m_pkParent->GetTrade().GetOutgoingRouteCapacity();
            int routesUsed = GameCore::Trade::Manager::Get().CountOutgoingRoutes(m_pkParent->GetID());
            if (routesAllowed <= routesUsed) return false;
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b07300
static void VisualizeGoodyBonus(GameCore::Player::ComponentID kComponentID,
                                const GameCore::PlotCoord & kLocation,
                                const GameCore::Definition::GoodyHutSubType * pkSubType,
                                GameCore::UnitTypes eUnit, int iAmount) {
    if (kComponentID.GetPlayer() == GameCore::PlayerTypes(-1)) return;
    if (!Context::Globals::ObserverCanSeePlayer(kComponentID.GetPlayer())) return;

    const GameCore::Definition::GoodyHutSubType_XP2 * const pkGoodyXP2Info =
        Definitions::GetGoodyHutSubType_XP2Definitions().Find(pkSubType->GetSubTypeGoodyHutHash());
    GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(kComponentID.GetPlayer());
    if (iAmount > 0 && pkGoodyXP2Info && pkGoodyXP2Info->IsStrategicResources()) {
        GameCore::ResourceTypes eBestResource = static_cast<GameCore::ResourceTypes>(-1);
        GameCore::EraTypes eBestEra = static_cast<GameCore::EraTypes>(-1);
        const GameCore::Definition::ResourceCollection & kResources = Definitions::GetResourceDefinitions();
        for (GameCore::Definition::Resource * kRes : kResources) {
            if (kRes->GetResourceClassTypeHash() != 0xc163880au) continue;
            const GameCore::ResourceTypes eResource =
                static_cast<GameCore::ResourceTypes>(kRes->GetCollectionIndex());
            if (!kPlayer.GetResources().IsResourceVisible(eResource)) continue;
            const int iCap = kPlayer.GetResources().GetResourceStockpileCap(eResource);
            if (kPlayer.GetResources().GetResourceAmount(
                    eResource, static_cast<GameCore::ResourceOwnershipTypes>(0), true) >= iCap) continue;

            const char * const prereqTech = kRes->GetPrereqTech();
            if (eBestResource != static_cast<GameCore::ResourceTypes>(-1)) {
                GameCore::EraTypes eEra = static_cast<GameCore::EraTypes>(-1);
                if (prereqTech) {
                    const GameCore::TechTypes resTech = static_cast<GameCore::TechTypes>(
                        kRes->GetPrereqTechReference()->GetCollectionIndex());
                    const GameCore::Definition::Technology * const & pTech =
                        Definitions::GetTechnologyDefinitions().Find(static_cast<unsigned int>(resTech));
                    if (pTech) {
                        const GameCore::Definition::Era * const pEra = pTech->GetEraReference();
                        if (pEra) eEra = static_cast<GameCore::EraTypes>(pEra->GetEraTypeHash());
                    }
                }
                const GameCore::EraTypes eMaxEra = Rules::Era::Get().GetMaxEra(eBestEra, eEra);
                if (eMaxEra == eEra) {
                    eBestResource = eResource;
                    eBestEra = eEra;
                }
            } else {
                eBestEra = static_cast<GameCore::EraTypes>(-1);
                if (prereqTech) {
                    GameCore::EraTypes eEra = static_cast<GameCore::EraTypes>(-1);
                    const GameCore::TechTypes resTech = static_cast<GameCore::TechTypes>(
                        kRes->GetPrereqTechReference()->GetCollectionIndex());
                    const GameCore::Definition::Technology * const & pTech =
                        Definitions::GetTechnologyDefinitions().Find(static_cast<unsigned int>(resTech));
                    if (pTech) {
                        const GameCore::Definition::Era * const pEra = pTech->GetEraReference();
                        if (pEra) eEra = static_cast<GameCore::EraTypes>(pEra->GetEraTypeHash());
                    }
                    eBestEra = eEra;
                }
                eBestResource = eResource;
            }
        }

        if (eBestResource != static_cast<GameCore::ResourceTypes>(-1)) {
            const GameCore::Definition::Resource * const pkResourceInfo =
                Definitions::GetResourceDefinitions().Find(static_cast<unsigned int>(eBestResource));
            Localization::String szString = Localization::Lookup(pkSubType->GetDescription());
            szString << iAmount << pkResourceInfo->GetTypeName() << pkResourceInfo->GetName();
            Reporting::Event::Send(0x45b517d6u, kComponentID,
                                   kLocation, szString);
        }
    } else if (static_cast<int>(eUnit) != -1 && iAmount > 0) {
        const GameCore::Definition::Unit * const pkDef =
            Definitions::GetUnitDefinitions().At(static_cast<unsigned int>(eUnit));
        if (!pkDef) return;
        const char * cName = pkDef->GetName();
        if (!cName) return;
        Localization::String szString = Localization::Lookup(pkSubType->GetDescription());
        szString << iAmount << cName;
        Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u, static_cast<unsigned int>(iAmount)),
                               kComponentID, kLocation, szString);
    } else if (iAmount > 0) {
        Localization::String szString = Localization::Lookup(pkSubType->GetDescription());
        szString << iAmount;
        Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u, static_cast<unsigned int>(iAmount)),
                               kComponentID, kLocation, szString);
    } else {
        Localization::String szString = Localization::Lookup(pkSubType->GetDescription());
        Reporting::Event::Send(0x45b517d6u, kComponentID,
                               kLocation, szString);
    }
}

// Linux XP2 RVA 0x2b06db0
void Goody_Hut::ApplyGoodyHut(GameCore::Unit::Instance * pkUnit,
                              const GameCore::Map::Plot::Instance * pkPlot,
                              GameCore::ImprovementTypes goodyHutType) {
    if (m_applyingGoody) return;
    m_applyingGoody = true;
    GameCore::Definition::GoodyHutSubTypeReference kGoodyTypes =
        GetNewType(pkUnit, pkPlot, goodyHutType);
    if (!kGoodyTypes) return;

    GameCore::GoodyHutTypes eGoodyChosen =
        static_cast<GameCore::GoodyHutTypes>(kGoodyTypes->GetCollectionIndex());
    GameEffects::DatabaseUtility & databaseUtility =
        Context::Globals::GetGame()->GetGameEffects()->GetDatabaseUtility();
    const char * modQuery = databaseUtility.GetGoodyHutSql();
    GameEffects::ModifierDefinitionReferenceList modifiers =
        databaseUtility.GetModifierDefinitions(modQuery, kGoodyTypes->GetSubTypeGoodyHut());
    int iAmount = -1;
    GameCore::YieldTypes eYield = GameCore::YieldTypes::NO_YIELD;
    GameCore::UnitTypes eUnit = GameCore::UnitTypes::NO_UNIT;
    for (const std::shared_ptr<GameEffects::IModifierDefinition> & mod : modifiers) {
        GameEffects::ArgumentProcessor args(
            mod->GetArguments(), GameEffects::ModifierObjectReference());
        iAmount = args.GetNumericValue("Amount", FixedPointT<8>(0)).AsInt();
        eUnit = static_cast<GameCore::UnitTypes>(args.GetDefinitionIndex(
            "UnitType", Definitions::GetUnitDefinitions(), -1));
        eYield = static_cast<GameCore::YieldTypes>(args.GetDefinitionIndex(
            "YieldType", Definitions::GetYieldDefinitions(), -1));
        if (eYield == GameCore::YIELD_FAITH || eYield == GameCore::YIELD_GOLD) {
            iAmount = Rules::Economic::Get().AdjustForGameSpeed(iAmount);
        }
    }

    if (pkUnit) {
        Unit::Placement::CompleteMovement(pkUnit);
        VisualizeGoodyBonus(pkUnit->GetComponentID(), pkUnit->GetLocation(), kGoodyTypes, eUnit, iAmount);
        auto * pGame = Context::Globals::GetGame();
        auto & signal = pGame->GetSignals().OnUnitTriggerGoodyHut;
        signal.Dispatch(pkUnit, eGoodyChosen);
        if (pkUnit->IsHuman()) {
            const char * promotionClass = pkUnit->GetDefinition()->GetPromotionClass();
            if (promotionClass && std::strcmp(promotionClass, "PROMOTION_CLASS_RECON") == 0) {
                int iExperienceFromGoodyHut = Context::Globals::GetParameters()->EXPERIENCE_ACTIVATE_GOODY_HUT();
                FixedPointT<8> xXPModifier = pkUnit->GetExperience().GetExperienceModifier(false);
                FixedPointT<8> xModifiedXP = xXPModifier * FixedPointT<8>(iExperienceFromGoodyHut);
                pkUnit->EditExperience().ChangeExperience(xModifiedXP.AsInt());
            }
            pkUnit->EditExperience().CheckPromoteNotification();
        }
        Reporting::Event::Send(0xc08fc0f9, pkUnit->GetComponentID(),
                               Utilities::MakeHash(kGoodyTypes->GetGoodyHut()),
                               Utilities::MakeHash(kGoodyTypes->GetSubTypeGoodyHut()));
    } else if (pkPlot && pkPlot->GetOwner() != GameCore::PlayerTypes(-1)) {
        auto & kPlayer = Context::Globals::GetPlayer(pkPlot->GetOwner());
        if (pkPlot->GetCityAttributes().GetOwningCity() != ComponentID(nullptr)) {
            GameCore::Player::CityID kPlotCity = pkPlot->GetCityAttributes().GetOwningCity();
            const GameCore::City::Instance * pkCity = City::CManager::GetCity(kPlotCity);
            if (pkCity) {
                VisualizeGoodyBonus(pkCity->GetComponentID(), pkPlot->GetLocation(), kGoodyTypes, eUnit, iAmount);
                auto * pGame = Context::Globals::GetGame();
                auto & signal = pGame->GetSignals().OnPlotTriggerGoodyHut;
                signal.Dispatch(pkPlot, eGoodyChosen);
                Reporting::Event::Send(0xc08fc0f9, pkCity->GetComponentID(),
                                       Utilities::MakeHash(kGoodyTypes->GetGoodyHut()),
                                       Utilities::MakeHash(kGoodyTypes->GetSubTypeGoodyHut()));
            }
        }
    }
    m_applyingGoody = false;
}

} // namespace GameCore::Player

#include "AutoVariableBodies.hpp"

namespace GameCore::Player {
Goody_Hut::~Goody_Hut() = default;
}
