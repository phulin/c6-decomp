#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder::Command {

class Manager {
public:
    // XP2 declaration 0x2d5a660
    void Add(GameCore::WorldBuilder::Command::Instance * pkInstance);
    // XP2 declaration 0x2d5cfb0
    Manager();
    // XP2 declaration 0x2d5cff0
    ~Manager();
    // XP2 declaration 0x2d5d030
    void Uninitialize();
    // XP2 declaration 0x2d5d050
    void Initialize();
    // XP2 declaration 0x2d5d060
    void ClearRedo();
    // XP2 declaration 0x2d5d070
    void ClearUndo();
    // XP2 declaration 0x2d5d090
    void Add(GameCore::WorldBuilder::Command::InstancePtr pkInstance);
    // XP2 declaration 0x2d5d150
    bool CanUndo();
    // XP2 declaration 0x2d5d160
    bool Undo();
    // XP2 declaration 0x2d5d210
    bool CanRedo();
    // XP2 declaration 0x2d5d230
    bool Redo();
    // XP2 declaration 0x2d5d2f0
    void StartBlock();
    // XP2 declaration 0x2d5d3c0
    void EndBlock();
    // XP2 declaration 0x2d5d430
    static GameCore::WorldBuilder::Command::Manager & GetInstance();
    // XP2 declaration 0x2d61550
    // DWARF: bool Do<GameCore::WorldBuilder::Map::CommandSetTerrain, GameCore::TerrainTypes &, GameCore::ContinentTypes &, GameCore::Map::Plot::Instance *&>(GameCore::TerrainTypes & args, GameCore::ContinentTypes & args, GameCore::Map::Plot::Instance *& args);
    bool Do(GameCore::TerrainTypes & args, GameCore::ContinentTypes & args2, GameCore::Map::Plot::Instance *& args3, xp2::Specialization<"GameCore::WorldBuilder::Map::CommandSetTerrain, GameCore::TerrainTypes &, GameCore::ContinentTypes &, GameCore::Map::Plot::Instance *&">);
    // XP2 declaration 0x2d61680
    // DWARF: bool Do<GameCore::WorldBuilder::Map::CommandSetTerrain, GameCore::TerrainTypes, GameCore::ContinentTypes &, GameCore::Map::Plot::Instance *&>(GameCore::TerrainTypes && args, GameCore::ContinentTypes & args, GameCore::Map::Plot::Instance *& args);
    bool Do(GameCore::TerrainTypes && args, GameCore::ContinentTypes & args2, GameCore::Map::Plot::Instance *& args3, xp2::Specialization<"GameCore::WorldBuilder::Map::CommandSetTerrain, GameCore::TerrainTypes, GameCore::ContinentTypes &, GameCore::Map::Plot::Instance *&">);
    // XP2 declaration 0x2d617b0
    // DWARF: bool Do<GameCore::WorldBuilder::Map::CommandSetFeature, GameCore::FeatureTypes &, GameCore::DirectionTypes &, GameCore::Map::Plot::Instance *&>(GameCore::FeatureTypes & args, GameCore::DirectionTypes & args, GameCore::Map::Plot::Instance *& args);
    bool Do(GameCore::FeatureTypes & args, GameCore::DirectionTypes & args2, GameCore::Map::Plot::Instance *& args3, xp2::Specialization<"GameCore::WorldBuilder::Map::CommandSetFeature, GameCore::FeatureTypes &, GameCore::DirectionTypes &, GameCore::Map::Plot::Instance *&">);
    // XP2 declaration 0x2d618f0
    // DWARF: bool Do<GameCore::WorldBuilder::Map::CommandSetImprovement, GameCore::ImprovementTypes &, GameCore::PlayerTypes &, GameCore::Map::Plot::Instance *&>(GameCore::ImprovementTypes & args, GameCore::PlayerTypes & args, GameCore::Map::Plot::Instance *& args);
    bool Do(GameCore::ImprovementTypes & args, GameCore::PlayerTypes & args2, GameCore::Map::Plot::Instance *& args3, xp2::Specialization<"GameCore::WorldBuilder::Map::CommandSetImprovement, GameCore::ImprovementTypes &, GameCore::PlayerTypes &, GameCore::Map::Plot::Instance *&">);
    // XP2 declaration 0x2d61a20
    // DWARF: bool Do<GameCore::WorldBuilder::Map::CommandSetResource, GameCore::ResourceTypes &, int &, GameCore::Map::Plot::Instance *&>(GameCore::ResourceTypes & args, int & args, GameCore::Map::Plot::Instance *& args);
    bool Do(GameCore::ResourceTypes & args, int & args2, GameCore::Map::Plot::Instance *& args3, xp2::Specialization<"GameCore::WorldBuilder::Map::CommandSetResource, GameCore::ResourceTypes &, int &, GameCore::Map::Plot::Instance *&">);
    // XP2 declaration 0x2d61b50
    // DWARF: bool Do<GameCore::WorldBuilder::Map::CommandSetRoute, GameCore::RouteTypes &, bool &, GameCore::Map::Plot::Instance *&>(GameCore::RouteTypes & args, bool & args, GameCore::Map::Plot::Instance *& args);
    bool Do(GameCore::RouteTypes & args, bool & args2, GameCore::Map::Plot::Instance *& args3, xp2::Specialization<"GameCore::WorldBuilder::Map::CommandSetRoute, GameCore::RouteTypes &, bool &, GameCore::Map::Plot::Instance *&">);
    // XP2 declaration 0x2d61c80
    // DWARF: bool Do<GameCore::WorldBuilder::Map::CommandEditRiver, bool &, GameCore::DirectionTypes &, GameCore::Map::Plot::Instance *&>(bool & args, GameCore::DirectionTypes & args, GameCore::Map::Plot::Instance *& args);
    bool Do(bool & args, GameCore::DirectionTypes & args2, GameCore::Map::Plot::Instance *& args3, xp2::Specialization<"GameCore::WorldBuilder::Map::CommandEditRiver, bool &, GameCore::DirectionTypes &, GameCore::Map::Plot::Instance *&">);
    // XP2 declaration 0x2d61db0
    // DWARF: bool Do<GameCore::WorldBuilder::Map::CommandEditCliff, bool &, GameCore::DirectionTypes &, GameCore::Map::Plot::Instance *&>(bool & args, GameCore::DirectionTypes & args, GameCore::Map::Plot::Instance *& args);
    bool Do(bool & args, GameCore::DirectionTypes & args2, GameCore::Map::Plot::Instance *& args3, xp2::Specialization<"GameCore::WorldBuilder::Map::CommandEditCliff, bool &, GameCore::DirectionTypes &, GameCore::Map::Plot::Instance *&">);
    // XP2 declaration 0x2d61f00
    // DWARF: bool Do<GameCore::WorldBuilder::Map::CommandSetRevealed, bool &, GameCore::PlayerTypes &, const GameCore::PlotCoord &>(bool & args, GameCore::PlayerTypes & args, const GameCore::PlotCoord & args);
    bool Do(bool & args, GameCore::PlayerTypes & args2, const GameCore::PlotCoord & args3, xp2::Specialization<"GameCore::WorldBuilder::Map::CommandSetRevealed, bool &, GameCore::PlayerTypes &, const GameCore::PlotCoord &">);
    // XP2 declaration 0x2d62030
    // DWARF: bool Do<GameCore::WorldBuilder::Map::CommandSetRevealed, bool &, GameCore::PlayerTypes &, GameCore::PlotCoord>(bool & args, GameCore::PlayerTypes & args, GameCore::PlotCoord && args);
    bool Do(bool & args, GameCore::PlayerTypes & args2, GameCore::PlotCoord && args3, xp2::Specialization<"GameCore::WorldBuilder::Map::CommandSetRevealed, bool &, GameCore::PlayerTypes &, GameCore::PlotCoord">);
    // XP2 declaration 0x2d6e6f0
    // DWARF: bool Do<GameCore::WorldBuilder::Player::CommandSetStartPos, const GameCore::PlotCoord &, GameCore::Map::StartPosInfo>(const GameCore::PlotCoord & args, GameCore::Map::StartPosInfo && args);
    bool Do(const GameCore::PlotCoord & args, GameCore::Map::StartPosInfo && args2, xp2::Specialization<"GameCore::WorldBuilder::Player::CommandSetStartPos, const GameCore::PlotCoord &, GameCore::Map::StartPosInfo">);
private:
    GameCore::WorldBuilder::Command::InstanceList m_kUndoList;  // 0x0
    GameCore::WorldBuilder::Command::InstanceList m_kRedoList;  // 0x18
    unsigned int m_uiBlockReferenceCount;  // 0x30
};

} // namespace xp2::GameCore::WorldBuilder::Command
