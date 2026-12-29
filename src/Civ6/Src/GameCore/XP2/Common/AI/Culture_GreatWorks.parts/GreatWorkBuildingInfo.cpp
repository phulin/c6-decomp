#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.parts/GreatWorkBuildingInfo.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.parts/Building_GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "au/GameCore/AI/GreatWorkBuildingInfo.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2054180
GreatWorkBuildingInfo::GreatWorkBuildingInfo(GameCore::BuildingTypes building, GameCore::IDType cityId,
                                             uint index,
                                             const GameCore::Definition::Building_GreatWork * slotDef,
                                             const GameCore::Player::Instance * player) {
    if (!slotDef) return;

    Index = index;
    BuildingType = building;
    CityId = cityId;
    Capacity = slotDef->GetNumSlots();
    SlotType = GameCore::Definition::Utility::NameToGreatWorkSlotType(slotDef->GetGreatWorkSlotTypeHash());
    ThemedByCreator = slotDef->IsThemingUniquePerson();
    ThemedByEra = slotDef->IsThemingSameEras();
    NonUniqueYieldScore = ValueManager::NormalizeYields(
        GameCore::FixedPoint{slotDef->GetNonUniquePersonYield()}, static_cast<GameCore::YieldTypes>(4), player);
    NonUniqueTourismScore = ValueManager::NormalizePseudoYields(
        GameCore::FixedPoint{slotDef->GetNonUniquePersonTourism()}, GameCore::PSEUDOYIELD_TOURISM, player,
        static_cast<GameCore::PlayerTypes>(-1));
    ThemedYieldBonus = slotDef->GetThemingYieldMultiplier();
    ThemedTourismBonus = slotDef->GetThemingTourismMultiplier();
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.parts/GreatWorkComboInfo.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_YieldChange.parts/GreatWork_YieldChange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/AI/GreatWorkComboInfo.cpp.h"

#include <algorithm>

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20543e0
GreatWorkComboInfo::GreatWorkComboInfo(GameCore::GreatWorkListIndex gwIndex, int index, int building,
                                       uint slot, const GameCore::Player::Instance* player) {
    Index = index;

    const GameCore::Game::GreatWork& gwItemDef =
        GameCore::Game::Culture::Get().GetGreatWorks().at(static_cast<uint>(gwIndex));
    const GameCore::Definition::GreatWork* const& gwDef =
        GameCore::Definitions::GetGreatWorkDefinitions().At(static_cast<uint>(gwItemDef.m_eType));

    GreatWorkListIndices.push_back(gwIndex);
    ObjectTypes.push_back(GameCore::GreatWorkObjectTypes(
        gwDef->GetGreatWorkObjectReference()->GetCollectionIndex()));
    Creators.push_back(GameCore::GreatPersonIndividualTypes(
        gwDef->GetGreatPersonReference()
            ? static_cast<int>(gwDef->GetGreatPersonReference()->GetCollectionIndex())
            : -1));
    Eras.push_back(GameCore::EraTypes(
        gwDef->GetEraReference()
            ? static_cast<int>(gwDef->GetEraReference()->GetCollectionIndex())
            : -1));
    Civilizations.push_back(gwItemDef.m_ePlayer);

    Building = building;
    OriginalSlot = slot;
    ThemedByCreator = static_cast<int>(Creators[0]) != -1;
    ThemedByEra = static_cast<int>(Eras[0]) != -1;
    DuplicateCreators = 0;
    DuplicateEras = 0;

    BaseYieldScore = 0;
    for (const GameCore::Definition::GreatWork_YieldChange* const& yieldChange : gwDef->GetYieldChanges()) {
        if (yieldChange) {
            BaseYieldScore += GameCore::AI::ValueManager::NormalizeYields(
                GameCore::FixedPoint(yieldChange->GetYieldChange()),
                static_cast<GameCore::YieldTypes>(yieldChange->GetYieldReference()->GetCollectionIndex()),
                player);
        }
    }

    BaseTourismScore = GameCore::AI::ValueManager::NormalizePseudoYields(
        GameCore::FixedPoint(gwDef->GetTourism()), GameCore::PSEUDOYIELD_TOURISM, player,
        GameCore::PlayerTypes(-1));
    WorkingScore = 0;
    AssignedScore = 0;
    GoalBuilding = -1;
}

// Linux XP2 RVA 0x20548a0
GreatWorkComboInfo GreatWorkComboInfo::operator+(const GreatWorkComboInfo& rhs) const {
    auto retVal = *this;
    if (!CanCombine(rhs)) {
        retVal.BaseTourismScore = 0;
        retVal.BaseYieldScore = 0;
        return retVal;
    }

    retVal.Index = -1;
    retVal.GreatWorkListIndices.push_back(rhs.GreatWorkListIndices.begin(), rhs.GreatWorkListIndices.size());
    retVal.ObjectTypes.push_back(rhs.ObjectTypes.begin(), rhs.ObjectTypes.size());
    retVal.Creators.push_back(rhs.Creators.begin(), rhs.Creators.size());
    retVal.Eras.push_back(rhs.Eras.begin(), rhs.Eras.size());
    retVal.Civilizations.push_back(rhs.Civilizations.begin(), rhs.Civilizations.size());

    if (Building != rhs.Building) retVal.Building = -1;
    retVal.OriginalSlot = -1;

    retVal.ThemedByCreator = ThemedByCreator && rhs.ThemedByCreator;
    if (retVal.ThemedByCreator &&
        std::count(retVal.ObjectTypes.begin(), retVal.ObjectTypes.end(), retVal.ObjectTypes[0]) !=
            retVal.ObjectTypes.size())
        retVal.ThemedByCreator = false;

    retVal.DuplicateCreators = 0;
    if (std::count(retVal.Eras.begin(), retVal.Eras.end(), GameCore::EraTypes(-1)) ==
        retVal.Eras.size()) {
        for (const GameCore::GreatPersonIndividualTypes& creator : retVal.Creators) {
            if (creator != GameCore::GreatPersonIndividualTypes(-1) &&
                std::count(retVal.Creators.begin(), retVal.Creators.end(), creator) != 1) {
                retVal.ThemedByCreator = false;
                ++retVal.DuplicateCreators;
            }
        }
    }

    retVal.ThemedByEra = ThemedByEra && rhs.ThemedByEra;
    if (retVal.ThemedByEra &&
        std::count(retVal.Eras.begin(), retVal.Eras.end(), retVal.Eras[0]) != retVal.Eras.size())
        retVal.ThemedByEra = false;

    retVal.DuplicateEras = 0;
    if (std::count(retVal.Creators.begin(), retVal.Creators.end(),
                   GameCore::GreatPersonIndividualTypes(-1)) == retVal.Creators.size()) {
        for (const GameCore::PlayerTypes& civ : retVal.Civilizations) {
            if (civ != GameCore::PlayerTypes(-1) &&
                std::count(retVal.Civilizations.begin(), retVal.Civilizations.end(), civ) != 1) {
                retVal.ThemedByEra = false;
                ++retVal.DuplicateEras;
            }
        }
    }

    retVal.WorkingScore += rhs.WorkingScore;
    return retVal;
}

} // namespace GameCore::AI
