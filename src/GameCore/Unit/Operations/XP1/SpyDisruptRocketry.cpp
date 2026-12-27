#include "GameCore/Unit/Operations/XP1/SpyDisruptRocketry.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/CivilizationLevelTypes.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitOperation.inl"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/XP1/SpyDisruptRocketry.cpp.h"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbaa50
void SpyDisruptRocketry::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dbaa80
SpyDisruptRocketry * SpyDisruptRocketry::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyDisruptRocketry.cpp",
        35, 51, 0) SpyDisruptRocketry();
}

// Linux XP2 RVA 0x2dbaaf0
UnitOperationTypes SpyDisruptRocketry::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbab20
SpyDisruptRocketry::SpyDisruptRocketry() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dbab50
bool SpyDisruptRocketry::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &, const GameCore::Map::Plot::Instance * pkPlot,
    bool, GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (!pkUnit) return false;

    const auto * pkUnitDefinition = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<uint>(pkUnit->GetType()));
    if (pkUnitDefinition && !pkUnitDefinition->IsSpy()) return false;
    if (!pkUnit->GetLocation().IsValid()) return false;
    if (!pkPlot->GetLocation().IsValid()) return false;
    if (pkPlot->GetOwner() == pkUnit->GetOwner()) return false;
    if (!pkPlot->IsCity()) return false;
    if (GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner()).GetDiplomacy().HasAllied(
            pkUnit->GetOwner())) return false;
    if (pkUnit->GetEspionage().GetOperation() != GameCore::UnitOperationTypes::NO_OPERATION) return false;
    if (GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner()).GetLevel() ==
        GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) return false;

    const auto * pkCity = GameCore::City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity());
    const auto & kOperations = GameCore::Definitions::GetUnitOperationDefinitions();
    const auto pDistrict = kOperations.Find(GetHash())->GetTargetDistrictReference();
    if (pDistrict) {
        auto eDistrict = static_cast<GameCore::DistrictTypes>(pDistrict->GetCollectionIndex());
        if (!pkCity->GetDistricts().HasDistrict(eDistrict, true, true) ||
            GameCore::Rules::Espionage::Get().IsRequiredDistrictContaminated(pkCity, eDistrict)) {
            return false;
        } else if (pkCity->GetDistricts().AreAllPillaged(eDistrict)) {
            return false;
        } else {
            if (pkResults) {
                using DestinationFixedArray = ::Types::Vector<unsigned int,
                    ::Types::LinearAlloc::DefaultInline<unsigned int, 128, 51, 0>>;
                DestinationFixedArray kDestinations;
                const auto * pkDistrict = pkCity->GetDistricts().GetDistrict(eDistrict, true);
                if (GameCore::Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                        pkUnit->GetOwner(), GetOperationType(), pkDistrict->GetLocation()))
                    return false;
                kDestinations.push_back(pkDistrict->GetPlot()->GetIndex());
                pkResults->SetVariant(0x7341ab55u, kDestinations.begin(), kDestinations.size());
            }
            return true;
        }
    }
    return false;
}

} // namespace GameCore::Unit::Operations::XP1
