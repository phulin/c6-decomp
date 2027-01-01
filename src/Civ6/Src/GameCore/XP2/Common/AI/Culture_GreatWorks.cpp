#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"

#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"

#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace GameCore::Definition {

 class Building_GreatWork;

} // namespace GameCore::Definition

namespace GameCore::Player {

 class Instance;

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::AI {

struct GreatWorkBuildingInfo {
    GameCore::BuildingTypes BuildingType;
    GameCore::IDType CityId;
    GameCore::GreatWorkSlotTypes SlotType;
    uint Capacity;
    uint Index;
    bool ThemedByCreator;
    bool ThemedByEra;
    GameCore::FixedPoint NonUniqueYieldScore;
    GameCore::FixedPoint NonUniqueTourismScore;
    int ThemedYieldBonus;
    int ThemedTourismBonus;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > EmptySlots;
    // XP2 declaration 0x2054180
    GreatWorkBuildingInfo(GameCore::BuildingTypes building, GameCore::IDType cityId, uint index, const GameCore::Definition::Building_GreatWork * slotDef, const GameCore::Player::Instance * player);
};

} // namespace GameCore::AI

namespace GameCore::Player {

 class Instance;

} // namespace GameCore::Player

namespace GameCore::AI {

struct GreatWorkComboInfo {
    int Index;
    ::Types::Vector<GameCore::GreatWorkListIndex, ::Types::LinearAlloc::Default<1, 0> > GreatWorkListIndices;
    ::Types::Vector<GameCore::GreatWorkObjectTypes, ::Types::LinearAlloc::Default<1, 0> > ObjectTypes;
    ::Types::Vector<GameCore::GreatPersonIndividualTypes, ::Types::LinearAlloc::Default<1, 0> > Creators;
    ::Types::Vector<GameCore::EraTypes, ::Types::LinearAlloc::Default<1, 0> > Eras;
    ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> > Civilizations;
    int Building;
    int OriginalSlot;
    bool ThemedByCreator;
    bool ThemedByEra;
    uint DuplicateCreators;
    uint DuplicateEras;
    GameCore::FixedPoint BaseYieldScore;
    GameCore::FixedPoint BaseTourismScore;
    GameCore::FixedPoint WorkingScore;
    GameCore::FixedPoint AssignedScore;
    int GoalBuilding;
    // XP2 declaration 0x20542d0
    GreatWorkComboInfo();
    // XP2 declaration 0x20543e0
    GreatWorkComboInfo(GameCore::GreatWorkListIndex gwIndex, int index, int building, uint slot, const GameCore::Player::Instance * player);
    // XP2 declaration 0x2054730
    bool CanCombine(const GameCore::AI::GreatWorkComboInfo & other) const;
    // XP2 declaration 0x20548a0
    GameCore::AI::GreatWorkComboInfo operator+(const GameCore::AI::GreatWorkComboInfo & rhs) const;
};

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ValidSubType.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_YieldChange.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/MathAlgorithm_GeneralizedAssignmentProblem.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerOperations.h"

#include "Civ6/Src/GameCore/Shared/MathAlgorithm_BoundedKnapsack.h"

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/Types/Types_BitField.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"

namespace GameCore::AI {

GreatWorkComboInfo::GreatWorkComboInfo()
    : Index(-1), Building(-1), OriginalSlot(-1), ThemedByCreator(true), ThemedByEra(true),
      DuplicateCreators(0), DuplicateEras(0), BaseYieldScore(0), BaseTourismScore(0),
      WorkingScore(0), AssignedScore(0), GoalBuilding(-1) {}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include <algorithm>

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

namespace GameCore {

extern GreatWorkObjectTypes GREATWORKOBJECT_ARTIFACT;

extern GreatWorkObjectTypes GREATWORKOBJECT_HERO;

extern GreatWorkObjectTypes GREATWORKOBJECT_LANDSCAPE;

extern GreatWorkObjectTypes GREATWORKOBJECT_PORTRAIT;

extern GreatWorkObjectTypes GREATWORKOBJECT_SCULPTURE;

extern GreatWorkObjectTypes GREATWORKOBJECT_RELIGIOUS;

extern GreatWorkObjectTypes GREATWORKOBJECT_WRITING;

extern GreatWorkObjectTypes GREATWORKOBJECT_MUSIC;

extern GreatWorkObjectTypes GREATWORKOBJECT_RELIC;

extern GreatWorkObjectTypes GREATWORKOBJECT_PRODUCT;

extern PseudoYieldTypes PSEUDOYIELD_TOURISM;

extern PseudoYieldTypes PSEUDOYIELD_TOURISM;

extern PseudoYieldTypes PSEUDOYIELD_TOURISM;

} // namespace GameCore

namespace Serialization {

// Linux XP2 RVA 0x2053dc0
OStream& operator<<(OStream& stream, const GameCore::AI::CultureAi_GreatWorks& value) {
    const int version = 3;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_greatWorkValues;
    stream << value.m_workingGreatWorkValues;
    return stream;
}

// Linux XP2 RVA 0x2053e30
IStream& operator>>(IStream& stream, GameCore::AI::CultureAi_GreatWorks& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    ReadVersioned(stream, value.m_greatWorkValues, version, 2, value.m_greatWorkValues);
    ReadVersioned(stream, value.m_workingGreatWorkValues, version, 2, value.m_workingGreatWorkValues);
    value.m_doneOffTurn = false;
    value.m_requests.clear();
    return stream;
}

} // namespace Serialization

// Linux XP2 RVA 0x2053ef0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CultureAi_GreatWorks & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// XP2 unwinds the artifact vector if constructing the art vector throws at 0x20559d2.

namespace GameCore::AI {

// Linux XP2 RVA 0x2053f80
CultureAi_GreatWorks::CultureAi_GreatWorks()
    : m_doneOffTurn(false) {}

// Linux XP2 RVA 0x2054010
void CultureAi_GreatWorks::Initialize(GameCore::Player::Instance * player) {
    m_player = player;
    m_doneOffTurn = false;
    m_requests.clear();
}

// Linux XP2 RVA 0x2054050
void CultureAi_GreatWorks::DoTurnActivate() {
    m_greatWorkValues = m_workingGreatWorkValues;
}

// Linux XP2 RVA 0x2054060
void CultureAi_GreatWorks::ExecuteRequests() {
    for (const auto& request : m_requests) {
        if (GameCore::Player::Operations::Manager::CanStart(
                m_player->GetID(), request, false, nullptr)) {
            GameCore::Messages::PlayerOperation operation(m_player->GetID(), request);
            operation.Execute();
        }
    }
    m_requests.clear();
}

// Linux XP2 RVA 0x2054130
GameCore::FixedPoint CultureAi_GreatWorks::GetGreatWorkValue(
        GameCore::GreatWorkListIndex index) const {
    const int i = static_cast<int>(index);
    if (i >= 0 && i < static_cast<int>(m_greatWorkValues.size()))
        return m_greatWorkValues[i];
    return GameCore::FixedPoint{100000};
}

// Linux XP2 RVA 0x2053f40
AutoVariableString CultureAi_GreatWorks::toString() const {
    AutoVariableString result;
    result.reserve(0x40);
    return result;
}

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

// Linux XP2 RVA 0x2054d10
void CultureAi_GreatWorks::Execute(const uint32) {
    using namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM;
    using Combo = GameCore::AI::GreatWorkComboInfo;
    using BuildingVector = ::Types::Vector<GameCore::AI::GreatWorkBuildingInfo,
        ::Types::LinearAlloc::Default<1, 0>>;
    using ComboVector = ::Types::Vector<Combo, ::Types::LinearAlloc::Default<1, 0>>;
    BuildingVector buildings;
    ComboVector works;

    buildings.reserve(m_player->GetCities().GetCount() * 5);
    works.reserve(GameCore::Game::Culture::Get().GetGreatWorks().size() *
                  GameCore::Game::Culture::Get().GetGreatWorks().size());

    for (const auto& city : m_player->GetCities()) {
        for (const auto& greatWorkBuilding : city.GetBuildings().GetGreatWorkBuildings()) {
            uint slotIndex = 0;
            for (const auto* const& slotDefinition : GameCore::Definitions::GetBuildingDefinitions()
                     .At(static_cast<uint>(greatWorkBuilding.m_eBuilding))->GetGreatWorkCollection()) {
                uint buildingIndex = buildings.size();
                buildings.emplace_back(greatWorkBuilding.m_eBuilding, city.GetID(), buildingIndex,
                                       slotDefinition, m_player.get());
                for (uint slot = 0; slot < slotDefinition->GetNumSlots(); ++slot) {
                    const auto& currentSlot = greatWorkBuilding.m_kSlots[slotIndex + slot];
                    if (currentSlot.m_eGreatWorkIndex != GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) {
                        uint workIndex = works.size();
                        works.emplace_back(currentSlot.m_eGreatWorkIndex, workIndex, buildingIndex,
                                           slotIndex + slot, m_player.get());
                    } else {
                        buildings.back().EmptySlots.push_back(slotIndex + slot);
                    }
                }
                slotIndex += slotDefinition->GetNumSlots();
            }
        }
    }

    const uint originalSize = works.size();
    for (uint i = 0; i < originalSize; ++i) {
        for (uint j = i + 1; j < originalSize; ++j) {
            const uint combinedIndex = works.size();
            if (!works[i].CanCombine(works[j]))
                continue;
            works.push_back(works[i] + works[j]);
            works.back().Index = combinedIndex;
            const Combo combinedWork = works.back();
            for (uint k = j + 1; k < originalSize; ++k) {
                if (!combinedWork.CanCombine(works[k]))
                    continue;
                works.push_back(combinedWork + works[k]);
                works.back().Index = works.size() - 1;
            }
        }
    }

    // Linux XP2 RVA 0x2056a10
    const auto profit = [&works, &buildings](uint workIndex, uint buildingIndex, uint) {
        const auto& building = buildings[buildingIndex];
        const auto& work = works[workIndex];
        bool validObjects = true;
        for (const auto& object : work.ObjectTypes) {
            bool valid = false;
            for (const auto& rule :
                    GameCore::Definitions::GetGreatWork_ValidSubTypeDefinitions()) {
                if (GameCore::GreatWorkSlotTypes(rule->GetSlotReference()->GetCollectionIndex()) ==
                        building.SlotType &&
                    GameCore::GreatWorkObjectTypes(rule->GetObjectReference()->GetCollectionIndex()) ==
                        object) {
                    valid = true;
                    break;
                }
            }
            validObjects &= valid;
        }
        if (!validObjects)
            return -1000;

        GameCore::FixedPoint score{std::max(
            0, static_cast<int>(work.GreatWorkListIndices.size()) - 1)};
        if (work.Building >= 0 && work.Building == static_cast<int>(buildingIndex))
            score += GameCore::FixedPoint{1};

        if (building.ThemedByCreator) {
            if (work.ThemedByCreator) {
                if (work.GreatWorkListIndices.size() == 3) {
                    score += (work.BaseTourismScore.ScaleByPercentage(
                                  GameCore::FixedPoint{100 + building.ThemedTourismBonus}, nullptr) +
                              work.BaseYieldScore.ScaleByPercentage(
                                  GameCore::FixedPoint{100 + building.ThemedYieldBonus}, nullptr)) *
                             GameCore::FixedPoint{static_cast<int>(work.GreatWorkListIndices.size())};
                } else {
                    score += (work.BaseTourismScore + work.BaseYieldScore) *
                             GameCore::FixedPoint{static_cast<int>(work.GreatWorkListIndices.size())};
                }
            } else {
                score += (work.BaseTourismScore + work.BaseYieldScore) *
                             GameCore::FixedPoint{static_cast<int>(
                                 work.GreatWorkListIndices.size()) -
                                 static_cast<int>(work.DuplicateCreators)} +
                         (building.NonUniqueTourismScore + building.NonUniqueYieldScore) *
                             GameCore::FixedPoint{static_cast<int>(work.DuplicateCreators)};
            }
        } else if (building.ThemedByEra) {
            if (work.ThemedByEra) {
                if (work.GreatWorkListIndices.size() == 3) {
                    score += (work.BaseTourismScore.ScaleByPercentage(
                                  GameCore::FixedPoint{100 + building.ThemedTourismBonus}, nullptr) +
                              work.BaseYieldScore.ScaleByPercentage(
                                  GameCore::FixedPoint{100 + building.ThemedYieldBonus}, nullptr)) *
                             GameCore::FixedPoint{static_cast<int>(work.GreatWorkListIndices.size())};
                } else {
                    score += (work.BaseTourismScore + work.BaseYieldScore) *
                             GameCore::FixedPoint{static_cast<int>(work.GreatWorkListIndices.size())};
                }
            } else {
                score += (work.BaseTourismScore + work.BaseYieldScore) *
                             GameCore::FixedPoint{static_cast<int>(
                                 work.GreatWorkListIndices.size()) -
                                 static_cast<int>(work.DuplicateEras)} +
                         (building.NonUniqueTourismScore + building.NonUniqueYieldScore) *
                             GameCore::FixedPoint{static_cast<int>(work.DuplicateEras)};
            }
        } else {
            score += (work.BaseTourismScore + work.BaseYieldScore) *
                     GameCore::FixedPoint{static_cast<int>(
                         work.GreatWorkListIndices.size())};
        }
        return (score - work.AssignedScore).AsInt();
    };

    // Linux XP2 RVA 0x2056fa0
    const auto weight = [&](uint workIndex, uint) {
        return works[workIndex].GreatWorkListIndices.size();
    };
    // Linux XP2 RVA 0x2057090
    const auto capacity = [&](uint buildingIndex) {
        return buildings[buildingIndex].Capacity;
    };
    // Linux XP2 RVA 0x2057170
    const auto assign = [&](uint workIndex, uint buildingIndex, uint, int) {
        const auto& work = works[workIndex];
        if (work.GreatWorkListIndices.size() == 3 &&
            (work.ThemedByCreator || work.ThemedByEra)) {
            const auto& building = buildings[buildingIndex];
            const auto delta =
                (work.BaseTourismScore * GameCore::FixedPoint{3}).ScaleByPercentage(
                    GameCore::FixedPoint{building.ThemedTourismBonus}, nullptr) +
                (work.BaseYieldScore * GameCore::FixedPoint{3}).ScaleByPercentage(
                    GameCore::FixedPoint{building.ThemedYieldBonus}, nullptr);
            for (const auto& index : work.GreatWorkListIndices) {
                for (auto& other : works) {
                    auto& indices = other.GreatWorkListIndices;
                    if (std::find(indices.begin(), indices.end(), index) != indices.end())
                        other.AssignedScore += delta;
                }
            }
        } else if (work.DuplicateCreators || work.DuplicateEras) {
            const auto& building = buildings[buildingIndex];
            const auto delta =
                (building.NonUniqueTourismScore - work.BaseTourismScore) +
                (building.NonUniqueYieldScore - work.BaseYieldScore);
            for (uint i = 0; i < work.GreatWorkListIndices.size(); ++i) {
                if (i != 0) {
                    const auto creator = std::find(work.Creators.begin(), work.Creators.end(),
                                                   work.Creators[i]);
                    const auto civilization = std::find(work.Civilizations.begin(),
                                                        work.Civilizations.end(),
                                                        work.Civilizations[i]);
                    if (i <= static_cast<uint>(creator - work.Creators.begin()) &&
                        i <= static_cast<uint>(civilization - work.Civilizations.begin()))
                        continue;
                } else {
                    continue;
                }
                for (auto& other : works) {
                    auto& indices = other.GreatWorkListIndices;
                    if (std::find(indices.begin(), indices.end(), work.GreatWorkListIndices[i]) !=
                        indices.end())
                        other.AssignedScore += delta;
                }
            }
        } else {
            for (uint i = 0; i < work.GreatWorkListIndices.size(); ++i) {
                for (auto& other : works) {
                    auto& indices = other.GreatWorkListIndices;
                    if (std::find(indices.begin(), indices.end(), work.GreatWorkListIndices[i]) !=
                        indices.end())
                        other.AssignedScore += GameCore::FixedPoint{1};
                }
            }
        }
        return 0;
    };

    // Linux XP2 RVA 0x20577d0
    const auto knapsack = [&](IntVector weights, IntVector profits, uint limit) {
        for (uint i = 0; i < works.size(); ++i)
            works[i].WorkingScore = profits[i];
        auto candidates = works;
        // Linux XP2 RVA 0x2057f30
        const auto better = [](const Combo& first, const Combo& second) {
            return first.WorkingScore > second.WorkingScore;
        };
        // Linux XP2 RVA 0x2057f10
        const auto size = [](const Combo& work) {
            return work.GreatWorkListIndices.size();
        };
        const auto last = GameCore::BOUNDEDKNAPSACK_ALGORITHM::bounded_knapsack(
            candidates.begin(), candidates.end(), limit, better, size);
        IntVector selected;
        selected.assign(weights.size(), 0);
        int order = 1;
        for (auto candidate = candidates.begin(); candidate != last; ++candidate) {
            // Linux XP2 RVA 0x2058a70
            const auto matches = [candidate](const Combo& work) {
                return work.Index == candidate->Index;
            };
            const auto found = std::find_if(works.begin(), works.end(), matches);
            const auto index = found - works.begin();
            selected[index] = order++;
        }
        return selected;
    };

    auto assignments = GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::generalized_assignment(
        works.size(), buildings.size(), [](IntVector&) {}, profit, weight, capacity,
        assign, knapsack, 1);
    for (uint i = 0; i < assignments.size(); ++i) {
        if (assignments[i] < 0)
            continue;
        const int toBuilding = assignments[i];
        auto& greatWork = works[i];
        for (auto& workIndex : greatWork.GreatWorkListIndices) {
            for (auto& ownedWork : works) {
                if (ownedWork.GreatWorkListIndices.size() > 1) break;
                if (ownedWork.GreatWorkListIndices.size() && ownedWork.GreatWorkListIndices[0] == workIndex)
                    ownedWork.GoalBuilding = toBuilding;
            }
        }
    }

    for (auto& work : works) {
        if (work.GreatWorkListIndices.size() > 1) break;
        if (work.GoalBuilding < 0 || work.GoalBuilding == work.Building) continue;

        GameCore::Player::Operations::Request request;
        Data::TypedVariantVectorMap greatWorkData;
        greatWorkData.SetVariant(0x0483191c, static_cast<int>(m_player->GetID()));
        greatWorkData.SetVariant(0x262cb79e, buildings[work.Building].CityId);
        greatWorkData.SetVariant(0x84dbad68, static_cast<int>(buildings[work.Building].BuildingType));
        greatWorkData.SetVariant(0xe5f2cf9b, buildings[work.GoalBuilding].CityId);
        greatWorkData.SetVariant(0xb18e6fa8, static_cast<int>(buildings[work.GoalBuilding].BuildingType));
        greatWorkData.SetVariant(0xdc6e26b0,
            static_cast<int>(work.GreatWorkListIndices[0]));

        if (!buildings[work.GoalBuilding].EmptySlots.empty()) {
            const int goalSlot = buildings[work.GoalBuilding].EmptySlots.back();
            greatWorkData.SetVariant(0x2baddf94, goalSlot);
            buildings[work.GoalBuilding].EmptySlots.resize(buildings[work.GoalBuilding].EmptySlots.size() - 1);
            buildings[work.Building].EmptySlots.push_back(work.OriginalSlot);
            work.OriginalSlot = goalSlot;
            work.Building = work.GoalBuilding;
        } else {
            for (auto& otherWork : works) {
                if (otherWork.GreatWorkListIndices.size() > 1) break;
                if (otherWork.Building == work.GoalBuilding && otherWork.GoalBuilding != work.GoalBuilding) {
                    greatWorkData.SetVariant(0x2baddf94, otherWork.OriginalSlot);
                    const int otherWorkSlot = otherWork.OriginalSlot;
                    otherWork.Building = work.Building;
                    otherWork.OriginalSlot = work.OriginalSlot;
                    work.Building = work.GoalBuilding;
                    work.OriginalSlot = otherWorkSlot;
                    break;
                }
            }
        }

        m_requests.push_back();
        GameCore::Player::Operations::Manager::MakeRequest(
            m_player->GetID(), GameCore::Player::Operations::Types::MOVE_GREAT_WORK,
            greatWorkData, &m_requests.back());
    }
    CalculateGreatWorkValues();
    m_doneOffTurn = true;
}

// Linux XP2 RVA 0x2055950
void CultureAi_GreatWorks::CalculateGreatWorkValues() {
    using namespace GameCore::Definitions;
    using Counts = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>;
    struct OwnedArtifacts {
        int NumFromEra;
        Counts NumFromCiv;

        // Linux XP2 RVA 0x2058c10
        OwnedArtifacts() : NumFromEra(0) {
            NumFromCiv.assign(64, 0);
        }
        // Linux XP2 RVA 0x2058cc0
        OwnedArtifacts(OwnedArtifacts&&) = default;
        // Linux XP2 RVA 0x2058b30
        ~OwnedArtifacts() = default;
    };
    struct OwnedArt {
        int NumOfType;
        Counts NumFromCreator;

        // Linux XP2 RVA 0x2058e70
        OwnedArt() : NumOfType(0) {
            NumFromCreator.assign(GetGreatPersonIndividualDefinitions().GetCount(), 0);
        }
        // Linux XP2 RVA 0x2058f30
        OwnedArt(OwnedArt&&) = default;
        // Linux XP2 RVA 0x2058d90
        ~OwnedArt() = default;
    };

    const auto& gameGreatWorks = GameCore::Game::Culture::Get().GetGreatWorks();
    m_workingGreatWorkValues.assign(gameGreatWorks.size(), GameCore::FixedPoint{0});

    ::Types::Vector<OwnedArtifacts, ::Types::LinearAlloc::Default<1, 0>> artifacts;
    artifacts.resize(GetEraDefinitions().GetCount());
    ::Types::Vector<OwnedArt, ::Types::LinearAlloc::Default<1, 0>> art;
    art.resize(GetGreatWorkObjectTypeDefinitions().GetCount());

    for (const auto& city : m_player->GetCities()) {
        for (const auto& greatWorkBuilding : city.GetBuildings().GetGreatWorkBuildings()) {
            const auto* const& buildingDefinition = GetBuildingDefinitions().At(
                static_cast<uint>(greatWorkBuilding.m_eBuilding));
            GameCore::FixedPoint themedYieldBonus{1};
            GameCore::FixedPoint themedTourismBonus{1};
            if (buildingDefinition) {
                for (const auto* const& slotDefinition :
                        buildingDefinition->GetGreatWorkCollection()) {
                    if (!slotDefinition)
                        continue;
                    themedYieldBonus += GameCore::FixedPoint{
                        slotDefinition->GetThemingYieldMultiplier() * 0.01f};
                    themedTourismBonus += GameCore::FixedPoint{
                        slotDefinition->GetThemingTourismMultiplier() * 0.01f};
                }
            }

            const bool isThemed = city.GetBuildings().IsBuildingThemedCorrectly(
                greatWorkBuilding.m_eBuilding);
            for (const auto& greatWorkSlot : greatWorkBuilding.m_kSlots) {
                const GameCore::GreatWorkListIndex workIndex = greatWorkSlot.m_eGreatWorkIndex;
                if (static_cast<int>(workIndex) == -1)
                    continue;
                const auto& gameGreatWork = gameGreatWorks[static_cast<uint>(workIndex)];
                const auto& greatWorkDefinition = GetGreatWorkDefinitions().At(
                    static_cast<uint>(gameGreatWork.m_eType));
                for (const auto* const& yieldChange :
                        greatWorkDefinition->GetYieldChanges()) {
                    if (!yieldChange)
                        continue;
                    m_workingGreatWorkValues[static_cast<int>(workIndex)] +=
                        GameCore::AI::ValueManager::NormalizeYields(
                            GameCore::FixedPoint{yieldChange->GetYieldChange()},
                            GameCore::YieldTypes(yieldChange->GetYieldReference()->GetCollectionIndex()),
                            m_player.get()) *
                        (isThemed ? themedYieldBonus : GameCore::FixedPoint{1});
                }

                m_workingGreatWorkValues[static_cast<int>(workIndex)] +=
                    GameCore::AI::ValueManager::NormalizePseudoYields(
                        GameCore::FixedPoint{greatWorkDefinition->GetTourism()},
                        GameCore::PSEUDOYIELD_TOURISM, m_player.get(), GameCore::PlayerTypes(-1)) *
                    (isThemed ? themedTourismBonus : GameCore::FixedPoint{1});

                if (isThemed)
                    continue;
                const int objectType = static_cast<int>(
                    greatWorkDefinition->GetGreatWorkObjectReference()->GetCollectionIndex());
                if (objectType == static_cast<int>(GameCore::GREATWORKOBJECT_ARTIFACT) ||
                    objectType == static_cast<int>(GameCore::GREATWORKOBJECT_HERO)) {
                    const auto artifactCiv = gameGreatWork.m_ePlayer;
                    if (!greatWorkDefinition->GetEraReference())
                        continue;
                    const int eraIndex = static_cast<int>(
                        greatWorkDefinition->GetEraReference()->GetCollectionIndex());
                    if (eraIndex == -1)
                        continue;
                    ++artifacts[eraIndex].NumFromEra;
                    ++artifacts[eraIndex].NumFromCiv[static_cast<int>(artifactCiv)];
                } else if (objectType == static_cast<int>(GameCore::GREATWORKOBJECT_LANDSCAPE) ||
                           objectType == static_cast<int>(GameCore::GREATWORKOBJECT_PORTRAIT) ||
                           objectType == static_cast<int>(GameCore::GREATWORKOBJECT_SCULPTURE) ||
                           objectType == static_cast<int>(GameCore::GREATWORKOBJECT_RELIGIOUS)) {
                    if (!greatWorkDefinition->GetGreatPersonReference())
                        continue;
                    const int creatorIndex = static_cast<int>(
                        greatWorkDefinition->GetGreatPersonReference()->GetCollectionIndex());
                    if (creatorIndex == -1)
                        continue;
                    ++art[objectType].NumOfType;
                    ++art[objectType].NumFromCreator[creatorIndex];
                }
            }
        }
    }

    const GameCore::FixedPoint discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    const int horizon = GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(
        GameCore::AI::ValueHorizon::STANDARD);
    for (uint i = 0; i < gameGreatWorks.size(); ++i) {
        if (m_workingGreatWorkValues[i] > GameCore::FixedPoint{0}) {
            m_workingGreatWorkValues[i] = GameCore::AI::ValueManager::DiscountTimedIncomeStream(
                m_workingGreatWorkValues[i], discount, 0, horizon);
            continue;
        }

        const auto& gameGreatWork = gameGreatWorks[i];
        const auto* greatWorkDefinition = GetGreatWorkDefinitions().At(
            static_cast<uint>(gameGreatWork.m_eType));
        if (!greatWorkDefinition)
            continue;
        const int objectType = static_cast<int>(
            greatWorkDefinition->GetGreatWorkObjectReference()->GetCollectionIndex());

        if (objectType == static_cast<int>(GameCore::GREATWORKOBJECT_WRITING) ||
            objectType == static_cast<int>(GameCore::GREATWORKOBJECT_MUSIC) ||
            objectType == static_cast<int>(GameCore::GREATWORKOBJECT_RELIC) ||
            objectType == static_cast<int>(GameCore::GREATWORKOBJECT_PRODUCT)) {
            for (const auto* const& yieldChange : greatWorkDefinition->GetYieldChanges()) {
                if (!yieldChange)
                    continue;
                m_workingGreatWorkValues[i] += GameCore::AI::ValueManager::NormalizeYields(
                    GameCore::FixedPoint{yieldChange->GetYieldChange()},
                    GameCore::YieldTypes(yieldChange->GetYieldReference()->GetCollectionIndex()), m_player.get());
            }
            m_workingGreatWorkValues[i] += GameCore::AI::ValueManager::NormalizePseudoYields(
                GameCore::FixedPoint{greatWorkDefinition->GetTourism()}, GameCore::PSEUDOYIELD_TOURISM, m_player.get(),
                GameCore::PlayerTypes(-1));
        } else if (objectType == static_cast<int>(GameCore::GREATWORKOBJECT_ARTIFACT) ||
                   objectType == static_cast<int>(GameCore::GREATWORKOBJECT_HERO)) {
            for (const auto* const& yieldChange : greatWorkDefinition->GetYieldChanges()) {
                if (!yieldChange)
                    continue;
                m_workingGreatWorkValues[i] += GameCore::AI::ValueManager::NormalizeYields(
                    GameCore::FixedPoint{yieldChange->GetYieldChange()},
                    GameCore::YieldTypes(yieldChange->GetYieldReference()->GetCollectionIndex()), m_player.get());
            }
            m_workingGreatWorkValues[i] += GameCore::AI::ValueManager::NormalizePseudoYields(
                GameCore::FixedPoint{greatWorkDefinition->GetTourism()}, GameCore::PSEUDOYIELD_TOURISM, m_player.get(),
                GameCore::PlayerTypes(-1));
            const auto artifactCiv = gameGreatWork.m_ePlayer;
            if (greatWorkDefinition->GetEraReference()) {
                const int eraIndex = static_cast<int>(
                    greatWorkDefinition->GetEraReference()->GetCollectionIndex());
                if (eraIndex != -1) {
                    if (!artifacts[eraIndex].NumFromEra ||
                        artifacts[eraIndex].NumFromCiv[static_cast<int>(artifactCiv)] > 0)
                        m_workingGreatWorkValues[i] *= GameCore::FixedPoint{0.5f};
                    else if (artifacts[eraIndex].NumFromEra >= 2)
                        m_workingGreatWorkValues[i] *= GameCore::FixedPoint{2};
                }
            }
        } else {
            for (const auto* const& yieldChange : greatWorkDefinition->GetYieldChanges()) {
                if (!yieldChange)
                    continue;
                m_workingGreatWorkValues[i] += GameCore::AI::ValueManager::NormalizeYields(
                    GameCore::FixedPoint{yieldChange->GetYieldChange()},
                    GameCore::YieldTypes(yieldChange->GetYieldReference()->GetCollectionIndex()), m_player.get());
            }
            m_workingGreatWorkValues[i] += GameCore::AI::ValueManager::NormalizePseudoYields(
                GameCore::FixedPoint{greatWorkDefinition->GetTourism()}, GameCore::PSEUDOYIELD_TOURISM, m_player.get(),
                GameCore::PlayerTypes(-1));
            if (greatWorkDefinition->GetGreatPersonReference()) {
                const int creatorIndex = static_cast<int>(
                    greatWorkDefinition->GetGreatPersonReference()->GetCollectionIndex());
                if (creatorIndex != -1) {
                    if (!art[objectType].NumOfType || art[objectType].NumFromCreator[creatorIndex] > 0)
                        m_workingGreatWorkValues[i] *= GameCore::FixedPoint{0.5f};
                    else if (art[objectType].NumOfType >= 2)
                        m_workingGreatWorkValues[i] *= GameCore::FixedPoint{2};
                }
            }
        }

        m_workingGreatWorkValues[i] = GameCore::AI::ValueManager::DiscountTimedIncomeStream(
            m_workingGreatWorkValues[i], discount, 0, horizon);
    }
}

} // namespace GameCore::AI
