#pragma once

#include "XP2/Types.hpp"

#include <EASTL/list.h>

namespace GameCore::WorldBuilder::Command {

class Manager {
public:
    // XP2 declaration 0x2d5a660
    void Add(GameCore::WorldBuilder::Command::Instance * pkInstance);
    Manager();
    ~Manager();
    void Uninitialize();
    // XP2 declaration 0x2d5d050
    void Initialize();
    void ClearRedo();
    void ClearUndo();
    // XP2 declaration 0x2d5d090
    void Add(GameCore::WorldBuilder::Command::InstancePtr pkInstance);
    bool CanUndo();
    // XP2 declaration 0x2d5d160
    bool Undo();
    bool CanRedo();
    // XP2 declaration 0x2d5d230
    bool Redo();
    // XP2 declaration 0x2d5d2f0
    void StartBlock();
    // XP2 declaration 0x2d5d3c0
    void EndBlock();
    // XP2 declaration 0x2d5d430
    static GameCore::WorldBuilder::Command::Manager & GetInstance();
    template<class tCommand, class... tCtorArgs>
    bool Do(tCtorArgs&&... args);
private:
    GameCore::WorldBuilder::Command::InstanceList m_kUndoList;  // 0x0
    GameCore::WorldBuilder::Command::InstanceList m_kRedoList;  // 0x18
    unsigned int m_uiBlockReferenceCount;  // 0x30
};

// XP2 declaration 0x2d61550
template<> bool Manager::Do<GameCore::WorldBuilder::Map::CommandSetTerrain, GameCore::TerrainTypes &, GameCore::ContinentTypes &, GameCore::Map::Plot::Instance *&>(GameCore::TerrainTypes & args, GameCore::ContinentTypes & args2, GameCore::Map::Plot::Instance *& args3);
// XP2 declaration 0x2d61680
template<> bool Manager::Do<GameCore::WorldBuilder::Map::CommandSetTerrain, GameCore::TerrainTypes, GameCore::ContinentTypes &, GameCore::Map::Plot::Instance *&>(GameCore::TerrainTypes && args, GameCore::ContinentTypes & args2, GameCore::Map::Plot::Instance *& args3);
// XP2 declaration 0x2d617b0
template<> bool Manager::Do<GameCore::WorldBuilder::Map::CommandSetFeature, GameCore::FeatureTypes &, GameCore::DirectionTypes &, GameCore::Map::Plot::Instance *&>(GameCore::FeatureTypes & args, GameCore::DirectionTypes & args2, GameCore::Map::Plot::Instance *& args3);
// XP2 declaration 0x2d618f0
template<> bool Manager::Do<GameCore::WorldBuilder::Map::CommandSetImprovement, GameCore::ImprovementTypes &, GameCore::PlayerTypes &, GameCore::Map::Plot::Instance *&>(GameCore::ImprovementTypes & args, GameCore::PlayerTypes & args2, GameCore::Map::Plot::Instance *& args3);
// XP2 declaration 0x2d61a20
template<> bool Manager::Do<GameCore::WorldBuilder::Map::CommandSetResource, GameCore::ResourceTypes &, int &, GameCore::Map::Plot::Instance *&>(GameCore::ResourceTypes & args, int & args2, GameCore::Map::Plot::Instance *& args3);
// XP2 declaration 0x2d61b50
template<> bool Manager::Do<GameCore::WorldBuilder::Map::CommandSetRoute, GameCore::RouteTypes &, bool &, GameCore::Map::Plot::Instance *&>(GameCore::RouteTypes & args, bool & args2, GameCore::Map::Plot::Instance *& args3);
// XP2 declaration 0x2d61c80
template<> bool Manager::Do<GameCore::WorldBuilder::Map::CommandEditRiver, bool &, GameCore::DirectionTypes &, GameCore::Map::Plot::Instance *&>(bool & args, GameCore::DirectionTypes & args2, GameCore::Map::Plot::Instance *& args3);
// XP2 declaration 0x2d61db0
template<> bool Manager::Do<GameCore::WorldBuilder::Map::CommandEditCliff, bool &, GameCore::DirectionTypes &, GameCore::Map::Plot::Instance *&>(bool & args, GameCore::DirectionTypes & args2, GameCore::Map::Plot::Instance *& args3);
// XP2 declaration 0x2d61f00
template<> bool Manager::Do<GameCore::WorldBuilder::Map::CommandSetRevealed, bool &, GameCore::PlayerTypes &, const GameCore::PlotCoord &>(bool & args, GameCore::PlayerTypes & args2, const GameCore::PlotCoord & args3);
// XP2 declaration 0x2d62030
template<> bool Manager::Do<GameCore::WorldBuilder::Map::CommandSetRevealed, bool &, GameCore::PlayerTypes &, GameCore::PlotCoord>(bool & args, GameCore::PlayerTypes & args2, GameCore::PlotCoord && args3);
// XP2 declaration 0x2d6e6f0
template<> bool Manager::Do<GameCore::WorldBuilder::Player::CommandSetStartPos, const GameCore::PlotCoord &, GameCore::Map::StartPosInfo>(const GameCore::PlotCoord & args, GameCore::Map::StartPosInfo && args2);

} // namespace GameCore::WorldBuilder::Command
