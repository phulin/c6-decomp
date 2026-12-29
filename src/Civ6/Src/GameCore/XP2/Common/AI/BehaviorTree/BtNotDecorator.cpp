#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtNotDecorator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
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
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.parts/Difficulty.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include <algorithm>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26da2f0
ACTION_STATE NotNode::Update(DecisionState &, NodeData &,
                             const GameCore::Player::Instance &,
                             BehaviorTree &) {
    return ACTION_STATE::BT_READY;
}

// Linux XP2 RVA 0x26da300
unsigned int NotNode::ParentUpdate(ACTION_STATE & currentState,
                                   ACTION_STATE childState,
                                   unsigned int,
                                   NodeData &,
                                   DecisionState & decision) {
    if (childState == ACTION_STATE::BT_SUCCESS ||
        childState == ACTION_STATE::BT_RUNNING) {
        currentState = ACTION_STATE::BT_FAILURE;
    } else if (childState == ACTION_STATE::BT_FAILURE) {
        currentState = ACTION_STATE::BT_SUCCESS;
    } else {
        currentState = childState;
    }

    return decision.Jump;
}

// Linux XP2 RVA 0x26da320
unsigned int DifficultyDecorator::Next(unsigned int current, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    return decision.StartAt;
}

// Linux XP2 RVA 0x26da330
ACTION_STATE DifficultyDecorator::Update(DecisionState & decision, NodeData & data, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    auto & myData = data.InDifficulty;
    if (myData.LowDifficulty == static_cast<HandicapTypes>(0) && myData.HighDifficulty == static_cast<HandicapTypes>(0)) {
        if (myData.LowEndDifficulty.Get() == nullptr) {
            myData.LowDifficulty = HandicapTypes::NO_HANDICAP;
        } else {
            const auto * difficultyDef = GameCore::Definitions::GetDifficultyDefinitions().Find(
                GameCore::Utilities::MakeHash(myData.LowEndDifficulty.Get()->c_str()));
            myData.LowDifficulty = difficultyDef != nullptr
                ? static_cast<HandicapTypes>(difficultyDef->GetCollectionIndex())
                : HandicapTypes::NO_HANDICAP;
        }

        if (myData.HighEndDifficulty.Get() == nullptr) {
            myData.HighDifficulty = HandicapTypes::NO_HANDICAP;
        } else {
            const auto * difficultyDef = GameCore::Definitions::GetDifficultyDefinitions().Find(
                GameCore::Utilities::MakeHash(myData.HighEndDifficulty.Get()->c_str()));
            myData.HighDifficulty = difficultyDef != nullptr
                ? static_cast<HandicapTypes>(difficultyDef->GetCollectionIndex())
                : HandicapTypes::NO_HANDICAP;
        }
    }

    if (myData.HighDifficulty == HandicapTypes::NO_HANDICAP &&
        myData.LowDifficulty == HandicapTypes::NO_HANDICAP)
        return ACTION_STATE::BT_ERROR;

    auto handicap = owner.GetHandicap();
    if (myData.ApplyToOpponent.Get() && *myData.ApplyToOpponent.Get())
        handicap = currentTree.GetTrigger().Handicap;

    if (handicap != HandicapTypes::NO_HANDICAP) {
        ACTION_STATE failCase = myData.FailIfOutside.Get() && *myData.FailIfOutside.Get()
            ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_SUCCESS;
        if (myData.LowDifficulty != HandicapTypes::NO_HANDICAP && handicap < myData.LowDifficulty) {
            decision.StartAt = decision.Jump;
            return failCase;
        }
        if (myData.HighDifficulty != HandicapTypes::NO_HANDICAP && handicap > myData.HighDifficulty) {
            decision.StartAt = decision.Jump;
            return failCase;
        }
    }

    decision.StartAt = decision.FirstChild;
    return ACTION_STATE::BT_READY;
}

// Linux XP2 RVA 0x26da4c0
unsigned int DifficultyDecorator::ParentUpdate(ACTION_STATE & currentState, ACTION_STATE childState, unsigned int childIndex, NodeData & data, DecisionState & decision) {
    if (childState != ACTION_STATE::BT_READY) {
        currentState = childState;
        return decision.Jump;
    }
    return 0;
}

// Linux XP2 RVA 0x26da570
ACTION_STATE HasPlayerAbilityDecorator::Update(DecisionState & decision, NodeData & data,
                                                const GameCore::Player::Instance & owner,
                                                BehaviorTree &) {
    HasPlayerAbilityData & myData = data.HasPlayerAbility;

    ACTION_STATE failState = ACTION_STATE::BT_SUCCESS;
    if (myData.FailIfNone.Get())
        failState = *myData.FailIfNone.Get() ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_SUCCESS;

    myData.HasPassed = false;
    if (myData.BuildersMakeWonders.Get() && *myData.BuildersMakeWonders.Get() &&
        owner.GetUnitModifiedWonderPercent() <= 0) {
        decision.StartAt = decision.Jump;
        return failState;
    }
    if (myData.BuildersMakeDistricts.Get() && *myData.BuildersMakeDistricts.Get() &&
        owner.GetUnitModifiedDistrictPercent() <= 0) {
        decision.StartAt = decision.Jump;
        return failState;
    }

    decision.StartAt = decision.FirstChild;
    myData.HasPassed = true;
    return ACTION_STATE::BT_READY;
}

// Linux XP2 RVA 0x26da630
unsigned int HasPlayerAbilityDecorator::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState & decision) {
    if (childState != ACTION_STATE::BT_READY) {
        currentState = childState;
        return decision.Jump;
    }
    return 0;
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26da700
unsigned int IntervalDecorator::Next(unsigned int current, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    return decision.StartAt;
}

// Linux XP2 RVA 0x26da780
unsigned int IntervalDecorator::ParentUpdate(ACTION_STATE & currentState,
                                             ACTION_STATE childState,
                                             unsigned int,
                                             NodeData & data,
                                             DecisionState & decision) {
    IntervalData & myData = data.Interval;
    if (childState == ACTION_STATE::BT_RUNNING) {
        myData.LastGoodUpdate = Context::Globals::GetGame()->GetCurrentGameTurn();
    }
    currentState = childState;
    return decision.Jump;
}

// Linux XP2 RVA 0x26da710
ACTION_STATE IntervalDecorator::Update(DecisionState & decision,
                                       NodeData & data,
                                       const GameCore::Player::Instance &,
                                       BehaviorTree &) {
    IntervalData & myData = data.Interval;
    if (myData.IntervalDuration.Get() == nullptr) return ACTION_STATE::BT_ERROR;

    int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    if (currentTurn > 1 && myData.LastGoodUpdate > 0 &&
        myData.LastGoodUpdate + *myData.IntervalDuration.Get() > currentTurn) {
        decision.StartAt = decision.Jump;
        return ACTION_STATE::BT_SUCCESS;
    }

    decision.StartAt = decision.FirstChild;
    return ACTION_STATE::BT_READY;
}

} // namespace GameCore::AI::BehaviorTree

#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26da800
ACTION_STATE TurnLimitDecorator::Update(DecisionState &, NodeData & data,
                                        const GameCore::Player::Instance &,
                                        BehaviorTree &) {
    if (!data.TurnLimit.TurnLimit.Get()) return ACTION_STATE::BT_ERROR;
    if (!data.TurnLimit.NumTurns)
        data.TurnLimit.NumTurns = Context::Globals::GetGame()->GetCurrentGameTurn();
    return ACTION_STATE::BT_READY;
}

// Linux XP2 RVA 0x26da840
unsigned int TurnLimitDecorator::ParentUpdate(ACTION_STATE & currentState,
                                               ACTION_STATE childState,
                                               unsigned int,
                                               NodeData & data,
                                               DecisionState & decision) {
    TurnLimitData & myData = data.TurnLimit;
    int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    bool isMinimumTurns = myData.TurnLimitIsMinimum.Get() != nullptr &&
                          *myData.TurnLimitIsMinimum.Get();
    int numTurnsRunning = currentTurn - myData.NumTurns;
    if (isMinimumTurns && numTurnsRunning <= *myData.TurnLimit.Get() &&
        childState != ACTION_STATE::BT_FAILURE && childState != ACTION_STATE::BT_ERROR) {
        currentState = ACTION_STATE::BT_RUNNING;
    } else if (childState == ACTION_STATE::BT_RUNNING &&
               currentTurn - myData.NumTurns >= GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                   *myData.TurnLimit.Get())) {
        if (myData.FailAtLimit.Get() == nullptr || *myData.FailAtLimit.Get()) {
            currentState = ACTION_STATE::BT_FAILURE;
        } else {
            currentState = ACTION_STATE::BT_SUCCESS;
        }
    } else {
        currentState = childState;
    }

    if (childState == ACTION_STATE::BT_READY) return 0;
    return decision.Jump;
}

// Linux XP2 RVA 0x26da980
unsigned int ContractManagerDecorator::Next(unsigned int, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    return decision.StartAt;
}

// Linux XP2 RVA 0x26da990
bool ContractManagerDecorator::UpdateContract(Control::Handle & contract,
                                               BehaviorTree & tree,
                                               bool pastLimit,
                                               bool blockChild,
                                               bool isCountdown,
                                               ACTION_STATE & state) {
    if (contract == nullptr) return true;

    using Progress = Control::Contract::ContractProgress;
    const Progress progress = contract->GetProgress();
    if (progress == Progress::CP_IN_PROGRESS) {
        if (blockChild)
            state = state == ACTION_STATE::BT_READY || state == ACTION_STATE::BT_SUCCESS ||
                    state == ACTION_STATE::BT_FAILURE ? ACTION_STATE::BT_RUNNING : state;
        return true;
    }

    if (progress == Progress::CP_CLAIMED || progress == Progress::CP_ACCEPTED) {
        if (pastLimit) {
            contract->FailContract();
            tree.RemoveContract(contract->GetId());
            contract.Release();
            state = state == ACTION_STATE::BT_RUNNING
                ? ACTION_STATE::BT_RUNNING : ACTION_STATE::BT_FAILURE;
        }
        if (blockChild)
            state = state == ACTION_STATE::BT_SUCCESS ? ACTION_STATE::BT_RUNNING : state;
        return false;
    }

    if (progress == Progress::CP_COMPLETED) {
        if (blockChild || isCountdown)
            state = std::max(state, ACTION_STATE::BT_SUCCESS);
        return true;
    }

    tree.RemoveContract(contract->GetId());
    contract.Release();
    state = std::max(state, ACTION_STATE::BT_FAILURE);
    return true;
}

// Linux XP2 RVA 0x26daae0
ACTION_STATE ContractManagerDecorator::Update(DecisionState & decision,
                                               NodeData & data,
                                               const Player::Instance &,
                                               BehaviorTree & tree) {
    ContractData & myData = data.Contracts;
    if ((!myData.Contract.Get() && !myData.MultiContracts.Get()) ||
        !myData.TurnsUntilRun.Get())
        return ACTION_STATE::BT_ERROR;

    int turnLimit = *myData.TurnsUntilRun.Get();
    int contractTurnsRemaining = myData.TurnsRemaining.Get() ? *myData.TurnsRemaining.Get() : -1;
    if (turnLimit < 0 && contractTurnsRemaining < 0)
        return ACTION_STATE::BT_ERROR;

    bool blockChildWhileRunning = myData.BlockWhileRunning.Get()
        ? *myData.BlockWhileRunning.Get() : true;
    decision.StartAt = decision.FirstChild;
    ACTION_STATE curState = ACTION_STATE::BT_READY;
    const int turnCount = myData.TurnsRunning;
    myData.TurnsRunning = static_cast<int>(static_cast<unsigned int>(turnCount) + 1);
    const bool pastTurnLimit = turnCount >= turnLimit && turnLimit >= 0;

    bool underRemainingTime = false;
    bool resetTurnCount = true;
    bool hasContract = false;

    if (myData.Contract.Get()) {
        int & contractId = *myData.Contract.Get();
        Control::Handle contract = tree.GetContract(contractId);
        resetTurnCount &= UpdateContract(contract, tree, pastTurnLimit,
                                         blockChildWhileRunning,
                                         contractTurnsRemaining >= 0, curState);
        if (contract != nullptr) {
            underRemainingTime |= contractTurnsRemaining >= 0 &&
                contract->TimeEstimate() >= 0 &&
                contract->TimeEstimate() < contractTurnsRemaining;
            hasContract = true;
        }
    }

    if (myData.MultiContracts.Get()) {
        for (auto & contractId : *myData.MultiContracts.Get()) {
            Control::Handle contract = tree.GetContract(contractId.Item);
            resetTurnCount &= UpdateContract(contract, tree, pastTurnLimit,
                                             blockChildWhileRunning,
                                             contractTurnsRemaining >= 0, curState);
            if (contract != nullptr) {
                underRemainingTime |= contractTurnsRemaining >= 0 &&
                    contract->TimeEstimate() >= 0 &&
                    contract->TimeEstimate() < contractTurnsRemaining;
                hasContract = true;
            }
        }
    }

    if (resetTurnCount)
        myData.TurnsRunning = 0;

    if (curState == ACTION_STATE::BT_FAILURE) {
        if (myData.Contract.Get()) {
            int & contractId = *myData.Contract.Get();
            Control::Handle contract = tree.GetContract(contractId);
            if (contract != nullptr)
                contract->FailContract();
        }
        if (myData.MultiContracts.Get()) {
            for (auto & contractId : *myData.MultiContracts.Get()) {
                Control::Handle contract = tree.GetContract(contractId.Item);
                if (contract != nullptr)
                    contract->FailContract();
            }
        }
        if (!blockChildWhileRunning && curState != ACTION_STATE::BT_FAILURE) {
            curState = ACTION_STATE::BT_READY;
            decision.StartAt = decision.FirstChild;
            myData.TurnsRunning = 0;
        }
    }

    if (curState == ACTION_STATE::BT_SUCCESS ||
        curState == ACTION_STATE::BT_FAILURE) {
        if (blockChildWhileRunning || curState == ACTION_STATE::BT_FAILURE)
            decision.StartAt = decision.Jump;
    } else if (blockChildWhileRunning &&
               (hasContract || curState == ACTION_STATE::BT_RUNNING)) {
        curState = ACTION_STATE::BT_RUNNING;
        decision.StartAt = decision.Jump;
    } else if (contractTurnsRemaining >= 0) {
        if (!underRemainingTime) {
            curState = ACTION_STATE::BT_RUNNING;
            decision.StartAt = decision.Jump;
        } else {
            curState = ACTION_STATE::BT_READY;
        }
    }

    return curState;
}

// Linux XP2 RVA 0x26daf90
unsigned int ContractManagerDecorator::ParentUpdate(ACTION_STATE & current,
                                                     ACTION_STATE child,
                                                     unsigned int,
                                                     NodeData & data,
                                                     DecisionState & decision) {
    if (current == ACTION_STATE::BT_READY) current = child;

    ContractData & myData = data.Contracts;
    if (myData.BlockWhileRunning.Get()) {
        myData.BlockWhileRunning.Get();
    }
    current = std::max(current, child);
    if (current != ACTION_STATE::BT_READY) return decision.Jump;
    return 0;
}

// Linux XP2 RVA 0x26daff0
const char* ContractManagerDecorator::Log(const NodeData& data, ACTION_STATE, const BehaviorTree& currentTree, ::String::Basic& output) {
    const auto& myData = data.Contracts;
    output.Empty();
    if (myData.Contract.Get()) {
        const int id = *myData.Contract.Get();
        const Control::Handle contract = currentTree.GetContract(id);
        if (id == 0 || id == -1 || !contract.get())
            output = "No contract,";
        else if (contract->GetProgress() == Control::Contract::ContractProgress::CP_IN_PROGRESS)
            output.Format("Contract %d: running,", id);
        else
            output.Format("Contract %d: waiting %d of %d turns,", *myData.Contract.Get(), myData.TurnsRunning,
                          *myData.TurnsUntilRun.Get());
    }
    if (myData.MultiContracts.Get()) {
        ::String::Basic text;
        for (const auto& item : *myData.MultiContracts.Get()) {
            const Control::Handle contract = currentTree.GetContract(item.Item);
            if (!contract.get() || item.Item == 0 || item.Item == uint(-1))
                text = "No contract,";
            else if (contract->GetProgress() == Control::Contract::ContractProgress::CP_IN_PROGRESS)
                text.Format("Contract %d: running,", item.Item);
            else
                text.Format("Contract %d: waiting %d of %d turns,", item.Item, myData.TurnsRunning,
                            *myData.TurnsUntilRun.Get());
            output += text;
        }
    }
    return output.c_str();
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26da4d0
const char* DifficultyDecorator::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.InDifficulty;
    const char* low = "Unbound";
    const char* high = "Unbound";
    if (myData.LowDifficulty != HandicapTypes::NO_HANDICAP)
        low = Definitions::GetDifficultyDefinitions().At(uint(myData.LowDifficulty))->GetDifficultyType();
    if (myData.HighDifficulty != HandicapTypes::NO_HANDICAP)
        high = Definitions::GetDifficultyDefinitions().At(uint(myData.HighDifficulty))->GetDifficultyType();
    output.Format("Difficulty %s to %s", low, high);
    return output.c_str();
}

// Linux XP2 RVA 0x26da640
const char* HasPlayerAbilityDecorator::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.HasPlayerAbility;
    const char* wonders = "--";
    if (myData.BuildersMakeWonders.Get()) wonders = *myData.BuildersMakeWonders.Get() ? "Wonders" : "--";
    const char* districts = "--";
    if (myData.BuildersMakeDistricts.Get()) districts = *myData.BuildersMakeDistricts.Get() ? "Wonders" : "--";
    output.Format("%s, %s, %s", wonders, districts, myData.HasPassed ? "Passed" : "Failed");
    return output.c_str();
}

// Linux XP2 RVA 0x26da7c0
const char* IntervalDecorator::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic&) {
    const auto& myData = data.Interval;
    if (myData.LastGoodUpdate > 0 &&
        myData.LastGoodUpdate + *myData.IntervalDuration.Get() > Context::Globals::GetGame()->GetCurrentGameTurn())
        return "BLOCKED";
    return "";
}

// Linux XP2 RVA 0x26da920
const char* TurnLimitDecorator::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.TurnLimit;
    output.Format("Child running %d of %d turns", Context::Globals::GetGame()->GetCurrentGameTurn() - myData.NumTurns,
                  myData.TurnLimit.Get() ? *myData.TurnLimit.Get() : -1);
    return output.c_str();
}

// Linux XP2 RVA 0x26da560
unsigned int HasPlayerAbilityDecorator::Next(unsigned int, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    return decision.StartAt;
}

} // namespace GameCore::AI::BehaviorTree
