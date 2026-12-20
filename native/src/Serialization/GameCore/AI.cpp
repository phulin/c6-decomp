#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Blackboard.hpp"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/StringTable.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/CityPlotReservationInfo.hpp"
#include "GameCore/AI/CitySettleSiteEvaluation.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/Control/ControlPriority.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Control/Instance.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/DiplomaticPreference.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/AI/ExplorationInfo.hpp"
#include "GameCore/AI/FlavorManager.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/MayhemTracker.hpp"
#include "GameCore/AI/Operation/TeamRequirement.hpp"
#include "GameCore/AI/PlayerKnowledge.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/AI/Trade/CityTradeConnection.hpp"
#include "GameCore/AI/TradeItem.hpp"
#include "GameCore/AI/WarKnowledge.hpp"
#include "Serialization/Array.inl"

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
    int version;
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

} // namespace Serialization
