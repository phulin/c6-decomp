#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#ifdef C6_LINUX
// XP2 calls the shared assignment operator from the FixedPoint copy constructor.
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
extern template FixedPointT<8>& FixedPointT<8>::operator=(const FixedPointT<8>&);
#endif

#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/FlavorManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.parts/Sequence.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/AI.cpp.h"
#include <cstring>

namespace Serialization {

// Linux XP2 RVA 0x1fd2c80
OStream& operator<<(OStream& stream, const GameCore::AI::CityPlotReservationInfo& value) {
    const int version = 1;
    stream << version;
    stream << value.Controller;
    stream << value.Value;
    stream << value.Tag;
    return stream;
}

// Linux XP2 RVA 0x1fd2cd0
IStream& operator>>(IStream& stream, GameCore::AI::CityPlotReservationInfo& value) {
    int version;
    stream >> version;
    stream >> value.Controller;
    stream >> value.Value;
    stream >> value.Tag;
    return stream;
}

// Linux XP2 RVA 0x1fd2f90
OStream& operator<<(OStream& stream, const GameCore::AI::CityBuild& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x1fd3340
IStream& operator>>(IStream& stream, GameCore::AI::CityBuild& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x1ffc7c0
OStream& operator<<(OStream& stream, const GameCore::AI::CityKnowledge& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x1ffc970
IStream& operator>>(IStream& stream, GameCore::AI::CityKnowledge& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x1ffd090
OStream& operator<<(OStream& stream, const GameCore::AI::PlayerKnowledge& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.m_playerId;
    stream << value.m_victoryProgress;
    return stream;
}

// Linux XP2 RVA 0x1ffd0e0
IStream& operator>>(IStream& stream, GameCore::AI::PlayerKnowledge& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_playerId;
    stream >> value.m_victoryProgress;
    return stream;
}

// Linux XP2 RVA 0x1ffd120
OStream& operator<<(OStream& stream, const GameCore::AI::WarKnowledge& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.m_opponent;
    stream << value.m_goalScore;
    stream << value.m_currentTally;
    stream << value.m_isActive;
    return stream;
}

// Linux XP2 RVA 0x1ffd180
IStream& operator>>(IStream& stream, GameCore::AI::WarKnowledge& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_opponent;
    stream >> value.m_goalScore;
    stream >> value.m_currentTally;
    stream >> value.m_isActive;
    return stream;
}

// Linux XP2 RVA 0x1ffd300
OStream& operator<<(OStream& stream, const GameCore::AI::CivKnowledge& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x1ffd410
IStream& operator>>(IStream& stream, GameCore::AI::CivKnowledge& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x2018250
OStream& operator<<(OStream& stream, const GameCore::AI::Control::Handle& value) {
    const int version = 1;
    stream << version;
    stream << value.m_player;
    stream << value.m_id;
    return stream;
}

// Linux XP2 RVA 0x20182a0
IStream& operator>>(IStream& stream, GameCore::AI::Control::Handle& value) {
    int version;
    stream >> version;
    stream >> value.m_player;
    stream >> value.m_id;
    return stream;
}

// Linux XP2 RVA 0x201c890
OStream& operator<<(OStream& stream, const GameCore::AI::Control::Factory& value) {
    const int version = 1;
    stream << version;
    stream << value.m_currentContractId;
    return stream;
}

// Linux XP2 RVA 0x201c8d0
IStream& operator>>(IStream& stream, GameCore::AI::Control::Factory& value) {
    int version;
    stream >> version;
    stream >> value.m_currentContractId;
    return stream;
}

// Linux XP2 RVA 0x201cde0
OStream& operator<<(OStream& stream, const GameCore::AI::Control::Instance& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x201ce50
IStream& operator>>(IStream& stream, GameCore::AI::Control::Instance& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x201cf60
OStream& operator<<(OStream& stream, const GameCore::AI::Control::Manager& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x201d0a0
IStream& operator>>(IStream& stream, GameCore::AI::Control::Manager& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x205b750
OStream& operator<<(OStream& stream, const GameCore::AI::TradeItem& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.GameTurn;
    stream << value.OtherPlayer;
    stream << value.ItemType;
    stream << value.ItemSubType;
    stream << value.ItemValue;
    return stream;
}

// Linux XP2 RVA 0x205b7c0
IStream& operator>>(IStream& stream, GameCore::AI::TradeItem& value) {
    unsigned int version;
    stream >> version;
    stream >> value.GameTurn;
    stream >> value.OtherPlayer;
    stream >> value.ItemType;
    stream >> value.ItemSubType;
    stream >> value.ItemValue;
    return stream;
}

// Linux XP2 RVA 0x2083db0
IStream& operator>>(IStream& stream, GameCore::AI::DiplomaticPreference& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::AI::DiplomaticPreference>(raw);
    return stream;
}

// Linux XP2 RVA 0x20a30f0
OStream& operator<<(OStream& stream, const GameCore::AI::Economic& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x20a3240
IStream& operator>>(IStream& stream, GameCore::AI::Economic& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x20ba5e0
OStream& operator<<(OStream& stream, const GameCore::AI::FlavorManager& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x20ba660
IStream& operator>>(IStream& stream, GameCore::AI::FlavorManager& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x20f4140
OStream& operator<<(OStream& stream, const GameCore::AI::MayhemTracker& value) {
    const int version = 1;
    stream << version;
    stream << value.m_currentMayhem;
    return stream;
}

// Linux XP2 RVA 0x20f4180
IStream& operator>>(IStream& stream, GameCore::AI::MayhemTracker& value) {
    int version;
    stream >> version;
    stream >> value.m_currentMayhem;
    return stream;
}

// Linux XP2 RVA 0x20f41b0
OStream& operator<<(OStream& stream, const GameCore::AI::GlobalAi& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x20f42b0
IStream& operator>>(IStream& stream, GameCore::AI::GlobalAi& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x211e160
OStream& operator<<(OStream& stream, const GameCore::AI::GrandStrategic& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x211e290
IStream& operator>>(IStream& stream, GameCore::AI::GrandStrategic& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x211e900
OStream& operator<<(OStream& stream, const GameCore::AI::CitySettleSiteEvaluation& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.Location;
    stream << value.Score;
    return stream;
}

// Linux XP2 RVA 0x211e950
IStream& operator>>(IStream& stream, GameCore::AI::CitySettleSiteEvaluation& value) {
    unsigned int version;
    stream >> version;
    stream >> value.Location;
    stream >> value.Score;
    return stream;
}

// Linux XP2 RVA 0x2134860
OStream& operator<<(OStream& stream, const GameCore::AI::Homeland& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x21348f0
IStream& operator>>(IStream& stream, GameCore::AI::Homeland& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x215bc20
OStream& operator<<(OStream& stream, const GameCore::AI::Operation::TeamRequirement& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.UnitTagHash;
    stream << value.UnitRequirementHash;
    stream << value.MinUnits;
    stream << value.MaxUnits;
    stream << value.MinPercentage;
    stream << value.MaxPercentage;
    stream << value.ReconsiderUntilReady;
    return stream;
}

// Linux XP2 RVA 0x2183d00
OStream& operator<<(OStream& stream, const GameCore::AI::Research& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x2183e20
IStream& operator>>(IStream& stream, GameCore::AI::Research& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x2195460
OStream& operator<<(OStream& stream, const GameCore::AI::Tactical& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x21954f0
IStream& operator>>(IStream& stream, GameCore::AI::Tactical& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x21a78b0
OStream& operator<<(OStream& stream, const GameCore::AI::ExplorationInfo& value) {
    const int version = 1;
    stream << version;
    stream << value.NumCells;
    stream << value.CellsVisible;
    stream << value.CellsRevealed;
    return stream;
}

// Linux XP2 RVA 0x21a7900
IStream& operator>>(IStream& stream, GameCore::AI::ExplorationInfo& value) {
    int version = 1;
    stream >> version;
    stream >> value.NumCells;
    stream >> value.CellsVisible;
    stream >> value.CellsRevealed;
    return stream;
}

// Linux XP2 RVA 0x21b4580
OStream& operator<<(OStream& stream, const GameCore::AI::Trade::CityTradeConnection& value) {
    const int version = 1;
    stream << version;
    stream << value.TradeCity;
    stream << value.RailConnection;
    stream << value.RailValue;
    return stream;
}

// Linux XP2 RVA 0x21b45d0
IStream& operator>>(IStream& stream, GameCore::AI::Trade::CityTradeConnection& value) {
    int version;
    stream >> version;
    stream >> value.TradeCity;
    stream >> value.RailConnection;
    stream >> value.RailValue;
    return stream;
}

// Linux XP2 RVA 0x26b38b0
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::BehaviorTree& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x26b3a40
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::BehaviorTree& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x26c3820
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::StringTable& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x26c3880
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::StringTable& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x26c38d0
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::Blackboard& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x26c39e0
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::Blackboard& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x26e4040
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::Manager& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x26e40c0
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::Manager& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x26e9eb0
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::DecisionState& value) {
    const int version = 1;
    stream << version;
    stream << value.FirstChild;
    stream << value.Jump;
    stream << value.LastChild;
    stream << value.Parent;
    stream << value.StartAt;
    return stream;
}

// Linux XP2 RVA 0x26e9f20
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::DecisionState& value) {
    int version;
    stream >> version;
    stream >> value.FirstChild;
    stream >> value.Jump;
    stream >> value.LastChild;
    stream >> value.Parent;
    stream >> value.StartAt;
    return stream;
}

// Linux XP2 RVA 0x2d4fb10
OStream& operator<<(OStream& stream, const GameCore::AI::Control::ControlPriority& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fb40
IStream& operator>>(IStream& stream, GameCore::AI::Control::ControlPriority& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::AI::Control::ControlPriority>(raw);
    return stream;
}

// Linux XP2 RVA 0x1ffcfe0
OStream& operator<<(OStream& stream, const GameCore::AI::BarbarianKnowledge& value) {
    stream << 1u;
    stream << value.m_campLocation;
    stream << value.m_turnsSinceObservation;
    WriteIndexToHash(stream, static_cast<uint>(value.m_guard), GameCore::Definitions::GetUnitDefinitions());
    return stream;
}

// Linux XP2 RVA 0x1ffd040
IStream& operator>>(IStream& stream, GameCore::AI::BarbarianKnowledge& value) {
    uint version;
    stream >> version;
    stream >> value.m_campLocation;
    stream >> value.m_turnsSinceObservation;
    value.m_guard = static_cast<GameCore::UnitTypes>(ReadHashToIndex(stream, GameCore::Definitions::GetUnitDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x215a380
OStream& operator<<(OStream& stream, const GameCore::AI::Move& value) {
    uint version = 2;
    stream << version;
    if (version == 1)
        EnumToStream(stream, value.m_move);
    else
        WriteIndexToHash(stream, static_cast<uint>(value.m_move), GameCore::Definitions::GetAllowedMoveDefinitions());
    stream << value.m_priority;
    return stream;
}

// Linux XP2 RVA 0x215a3f0
IStream& operator>>(IStream& stream, GameCore::AI::Move& value) {
    uint version;
    stream >> version;
    if (version == 1)
        EnumFromStream(stream, value.m_move);
    else
        value.m_move = static_cast<GameCore::AI::MoveType>(
            ReadHashToIndex(stream, GameCore::Definitions::GetAllowedMoveDefinitions()));
    stream >> value.m_priority;
    return stream;
}

// Linux XP2 RVA 0x215a450
OStream& operator<<(OStream& stream, const GameCore::AI::MoveList& value) {
    stream << 1u;
    stream << value.m_baseMoves;
    stream << value.m_moves;
    return stream;
}

// Linux XP2 RVA 0x215a4a0
IStream& operator>>(IStream& stream, GameCore::AI::MoveList& value) {
    uint version;
    stream >> version;
    stream >> value.m_baseMoves;
    stream >> value.m_moves;
    return stream;
}

// Linux XP2 RVA 0x26e9e90
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::ACTION_STATE& state) {
    EnumToStream(stream, state);
    return stream;
}

// Linux XP2 RVA 0x26e9ea0
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::ACTION_STATE& state) {
    EnumFromStream(stream, state);
    return stream;
}

// Linux XP2 RVA 0x26e9f80
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::NodeDefinition& value) {
    const int version = 3;
    stream << version;
    EnumToStream(stream, value.NodeShape);
    WriteIndexToHash(stream, static_cast<uint>(value.NodeType), GameCore::Definitions::GetNodeDefinitionDefinitions());
    value.Data.WriteNodeData(stream, value.NodeType);
    stream << value.NumSharedData;
    return stream;
}

// Linux XP2 RVA 0x26eaf70
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::NodeDefinition& value) {
    int version;
    stream >> version;
    std::memset(&value.Data, 0, sizeof(value.Data));
    EnumFromStream(stream, value.NodeShape);
    if (version < 2) EnumFromStream(stream, value.NodeType);
    value.NodeType = static_cast<GameCore::AI::BehaviorTree::NODE_TYPE>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetNodeDefinitionDefinitions(),
                                 version, 2, static_cast<int>(value.NodeType)));
    value.Data.ReadNodeData(stream, value.NodeType);
    ReadVersioned(stream, value.NumSharedData, version, 3, 0);
    return stream;
}

} // namespace Serialization
