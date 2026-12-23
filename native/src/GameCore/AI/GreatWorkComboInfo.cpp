#include "GameCore/AI/GreatWorkComboInfo.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWork_YieldChange.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/GreatWork.hpp"
#include "GameCore/Game/GreatWorkList.hpp"
#include "GameCore/PseudoYieldTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "FixedPointT.inl"
#include "Types/VectorLifetime.inl"

#include <algorithm>

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20542d0
GreatWorkComboInfo::GreatWorkComboInfo()
    : Index(-1), Building(-1), OriginalSlot(-1), ThemedByCreator(true), ThemedByEra(true),
      DuplicateCreators(0), DuplicateEras(0), BaseYieldScore(0), BaseTourismScore(0),
      WorkingScore(0), AssignedScore(0), GoalBuilding(-1) {}

// Linux XP2 RVA 0x2054730
bool GreatWorkComboInfo::CanCombine(const GreatWorkComboInfo& other) const {
    if (GreatWorkListIndices.size() == 0 || other.GreatWorkListIndices.size() == 0)
        return true;

    if (std::find(Creators.begin(), Creators.end(), GreatPersonIndividualTypes(-1)) == Creators.end() &&
        std::find(other.Creators.begin(), other.Creators.end(), GreatPersonIndividualTypes(-1)) == other.Creators.end())
        return true;

    if (std::find(Eras.begin(), Eras.end(), EraTypes(-1)) == Eras.end() &&
        std::find(other.Eras.begin(), other.Eras.end(), EraTypes(-1)) == other.Eras.end())
        return true;

    return ObjectTypes[0] == other.ObjectTypes[0];
}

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
    } else {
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
    }
    return retVal;
}

} // namespace GameCore::AI
