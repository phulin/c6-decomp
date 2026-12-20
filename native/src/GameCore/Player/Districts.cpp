#include "GameCore/Player/Districts.hpp"
#include "AutoVariableString.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ae08f0
Districts::~Districts() { Uninitialize(); }

// Linux XP2 RVA 0x2ae1800
void Districts::AddDistrictCreateYield(GameCore::YieldTypes yield, GameCore::DistrictTypes district, int amount, bool per_appeal, bool require_improvement, GameCore::ImprovementTypes improvement) {
    DistrictCreateYield row;
    row.m_eYield = yield;
    row.m_eDistrict = district;
    row.m_iAmount = amount;
    row.m_bYieldBasedOnAppeal = per_appeal;
    row.m_bMustReplaceImprovement = require_improvement;
    row.m_eImprovement = improvement;
    m_aCreationYields.edit().push_back(row);
}

// Linux XP2 RVA 0x2ae1eb0
void Districts::AddDistrictAndBuildingsCreateUnitWithAbilityByClass(GameCore::UnitAbilityTypes ability, GameCore::DistrictTypes type, GameCore::UnitPromotionClassTypes promotion_class) {
    DistrictAndBuildingsCreateUnitWithAbilityByClass row;
    row.m_eAbility = ability;
    row.m_eDistrict = type;
    row.m_ePromotionClass = promotion_class;
    m_aDistrictAndBuildingsCreationUnits.edit().push_back(row);
}

// Linux XP2 RVA 0x2ae2300
void Districts::SetDistrictUnlockCivic(GameCore::DistrictTypes district, GameCore::CivicTypes civic) {
    DistrictUnlockCivic row;
    row.m_eDistrict = district;
    row.m_eCivic = civic;
    m_aUnlockCivics.edit().push_back(row);
}

// Linux XP2 RVA 0x2ae2410
void Districts::SetDistrictUnlockTech(GameCore::DistrictTypes district, GameCore::TechTypes tech) {
    DistrictUnlockTech row;
    row.m_eDistrict = district;
    row.m_eTechnology = tech;
    m_aUnlockTechs.edit().push_back(row);
}

} // namespace GameCore::Player
