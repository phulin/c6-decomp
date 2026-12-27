#include "GameCore/Definition/ImprovementBuild.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/ImprovementReference.hpp"
#include "GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/DomainTypes.hpp"
#include "GameCore/FormationClassTypes.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Unit/Functions.cpp.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c41200
void AdjustParent(Instance * pkInstance, const GameCore::PlotCoord & kLocation) {
    bool bIsReparented = false;
    if (pkInstance->GetDomain() != GameCore::DomainTypes::DOMAIN_AIR ||
        pkInstance->GetFormationClass() != GameCore::FormationClassTypes::FORMATION_CLASS_AIR) return;

    GameCore::ObjectPairing::Manager & kPairingMgr =
        GameCore::ObjectPairing::Manager::GetInstance();
    const GameCore::Map::Plot::Instance * pDestinationPlot =
        GameCore::Context::Globals::GetMap()->GetPlot(kLocation);

    GameCore::Player::DistrictID kID = pDestinationPlot->GetCityAttributes().GetDistrict();
    if (kID.IsValid() && pkInstance->GetOwner() == kID.GetOwner()) {
        GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(kID.GetOwner());
        GameCore::District::Instance * pkDistrict = kPlayer.GetDistricts().Find(kID.GetID());
        if (pkDistrict && pkDistrict->GetAirSlots() > 0 &&
            pkDistrict->GetAirUnitCount() < pkDistrict->GetAirSlots()) {
            kPairingMgr.MoveChild(pkDistrict->GetComponentID(), pkInstance->GetComponentID());
            bIsReparented = true;
        }
    }

    if (!bIsReparented && pDestinationPlot &&
        pDestinationPlot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1) &&
        pDestinationPlot->GetImprovementOwner() == pkInstance->GetOwner()) {
        const GameCore::Definition::ImprovementReference & improvementDef =
            GameCore::Definitions::GetImprovementDefinitions().At(
                static_cast<uint>(pDestinationPlot->GetImprovementType()));
        const int airSlotCount = improvementDef->GetAirSlots();
        if (airSlotCount > 0) {
            if (airSlotCount > kPairingMgr.GetNumChildren(pDestinationPlot->GetImprovementID())) {
                bIsReparented = kPairingMgr.MoveChild(pDestinationPlot->GetImprovementID(),
                                                      pkInstance->GetComponentID());
            }
        }
    }

    if (!bIsReparented) {
        const GameCore::Map::UnitContainer & kUnits =
            GameCore::Context::Globals::GetMap()->GetUnits();
        const GameCore::Map::ComponentIDFixedVector & kUnitList = kUnits.GetUnits(kLocation, 0u);
        auto itr = kUnitList.begin();
        for (; itr != kUnitList.end(); ++itr) {
            if (!itr->IsValid()) continue;

            GameCore::Player::Instance & kPlayer =
                GameCore::Context::Globals::GetPlayer(itr->GetOwner());
            if (kPlayer.GetID() != pkInstance->GetOwner()) continue;

            GameCore::Unit::Instance * pkUnit = kPlayer.GetUnits().Find(itr->GetID());
            if (!pkUnit || pkUnit->GetAirSlots() <= 0) continue;

            const int airSlotCount = pkUnit->GetAirSlots();
            if (airSlotCount > kPairingMgr.GetNumChildren(pkUnit->GetComponentID())) {
                GameCore::ObjectPairing::Manager & kPairingMgr =
                    GameCore::ObjectPairing::Manager::GetInstance();
                kPairingMgr.MoveChild(pkUnit->GetComponentID(), pkInstance->GetComponentID());
            }
        }
    }
}

} // namespace GameCore::Unit
