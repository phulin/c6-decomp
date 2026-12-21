#include "GameCore/Unit/Operations/XP1/SpyStealTechBoost.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/CivilizationLevelTypes.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"

namespace Localization {
String Lookup(const char * key);
}

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc10f0
void SpyStealTechBoost::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc1120
SpyStealTechBoost * SpyStealTechBoost::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyStealTechBoost.cpp",
        40, 51, 0) SpyStealTechBoost();
}

// Linux XP2 RVA 0x2dc1190
UnitOperationTypes SpyStealTechBoost::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc11c0
SpyStealTechBoost::SpyStealTechBoost() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc11f0
bool SpyStealTechBoost::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &, const GameCore::Map::Plot::Instance * pkPlot,
    bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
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
    if (pkUnit->GetEspionage().GetOperation() != static_cast<GameCore::UnitOperationTypes>(-1)) return false;
    if (GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner()).GetLevel() ==
        GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) return false;

    const auto & pkPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(pkUnit->GetOwner());
    const int iNumTechsResearched = pkPlayer.GetTechs().GetNumTechsResearched(false);
    const bool bHasTechToSteal = iNumTechsResearched != pkPlayer.GetTechs().NumTechs();
    if (!bHasTechToSteal) return false;
    if (bIsExclusionTest) return bHasTechToSteal;

    ::Types::Vector<uint, ::Types::LinearAlloc::DefaultInline<uint, 128, 51, 0>> aDestinationPlots;
    const auto * pkOperationDefinition = GameCore::Definitions::GetUnitOperationDefinitions().Find(
        static_cast<uint>(GetHash()));
    const auto * pkTargetDistrict = pkOperationDefinition->GetTargetDistrictReference();
    if (!pkTargetDistrict) return false;

    const auto * pkCity = GameCore::City::CManager::GetCity(
        pkPlot->GetCityAttributes().GetOwningCity());
    const auto * pkDistrict = pkCity->GetDistricts().GetDistrict(
        static_cast<GameCore::DistrictTypes>(pkTargetDistrict->GetCollectionIndex()), true);
    if (!pkDistrict) return false;
    if (GameCore::Rules::Espionage::Get().IsRequiredDistrictContaminated(pkCity,
            static_cast<GameCore::DistrictTypes>(pkTargetDistrict->GetCollectionIndex()))) return false;

    bool bCanStart = GameCore::Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
        pkUnit->GetOwner(), GetOperationType(), pkDistrict->GetLocation());
    if (bIsExclusionTest | bCanStart) {
        bCanStart ^= 1;
        return bCanStart;
    }

    if (pkResults) {
        aDestinationPlots.push_back(pkDistrict->GetPlot()->GetIndex());
        pkResults->SetVariant(0x7341ab55u, aDestinationPlots.begin(), aDestinationPlots.size());
    }
    if (GameCore::Unit::Operations::SpyStealTechBoost::FindBestBoostToSteal(
            pkUnit->GetOwner(), pkPlot->GetOwner()) != static_cast<GameCore::TechTypes>(-1)) return true;
    if (!pkResults) return false;

    const auto text = Localization::Lookup("LOC_ESPIONAGE_NO_TECH_BOOST_TO_STEAL");
    GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
    return false;
}

// Linux XP2 RVA 0x2dc1580
GameCore::TechTypes SpyStealTechBoost::_FindBestBoostToSteal(GameCore::PlayerTypes eSpyingPlayer,
    GameCore::PlayerTypes eTargetedPlayer) const {
    if (eSpyingPlayer == static_cast<GameCore::PlayerTypes>(-1) ||
        eTargetedPlayer == static_cast<GameCore::PlayerTypes>(-1))
        return static_cast<GameCore::TechTypes>(-1);
    return GameCore::Context::Globals::GetPlayer(eSpyingPlayer).GetTechs().FindBestTechtoStealFromPlayer(
        eTargetedPlayer);
}

} // namespace GameCore::Unit::Operations::XP1
