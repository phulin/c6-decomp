
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Command::BlockCommand
// XP2 pending 0x2d5d6b0
GameCore::WorldBuilder::Command::BlockCommand::~BlockCommand() {
    throw "TODO: reconstruct 0x2d5d6b0";
}
// XP2 pending 0x2d5d6d0
GameCore::WorldBuilder::Command::BlockCommand::~BlockCommand() {
    throw "TODO: reconstruct 0x2d5d6d0";
}
// XP2 pending 0x2d5d6f0
uint GameCore::WorldBuilder::Command::BlockCommand::GetType() const {
    throw "TODO: reconstruct 0x2d5d6f0";
}
// XP2 pending 0x2d5cd40
GameCore::WorldBuilder::Command::BlockCommand::BlockCommand() {
    throw "TODO: reconstruct 0x2d5cd40";
}
// XP2 pending 0x2d5cd70
const char * GameCore::WorldBuilder::Command::BlockCommand::GetName() const {
    throw "TODO: reconstruct 0x2d5cd70";
}
// XP2 pending 0x2d5cd80
bool GameCore::WorldBuilder::Command::BlockCommand::CanUndo() const {
    throw "TODO: reconstruct 0x2d5cd80";
}
// XP2 pending 0x2d5cd90
bool GameCore::WorldBuilder::Command::BlockCommand::Undo() {
    throw "TODO: reconstruct 0x2d5cd90";
}
// XP2 pending 0x2d5ce30
bool GameCore::WorldBuilder::Command::BlockCommand::CanRedo() const {
    throw "TODO: reconstruct 0x2d5ce30";
}
// XP2 pending 0x2d5ced0
bool GameCore::WorldBuilder::Command::BlockCommand::Redo() {
    throw "TODO: reconstruct 0x2d5ced0";
}
// XP2 pending 0x2d5d600
bool GameCore::WorldBuilder::Command::BlockCommand::IsClosed() const {
    throw "TODO: reconstruct 0x2d5d600";
}
// XP2 pending 0x2d5cf70
void GameCore::WorldBuilder::Command::BlockCommand::SetClosed(bool bState) {
    throw "TODO: reconstruct 0x2d5cf70";
}
// XP2 pending 0x2d5cf80
void GameCore::WorldBuilder::Command::BlockCommand::Add(GameCore::WorldBuilder::Command::InstancePtr pkInstance) {
    throw "TODO: reconstruct 0x2d5cf80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Command::Manager
// XP2 pending 0x2d5cfb0
GameCore::WorldBuilder::Command::Manager::Manager() {
    throw "TODO: reconstruct 0x2d5cfb0";
}
// XP2 pending 0x2d5cff0
GameCore::WorldBuilder::Command::Manager::~Manager() {
    throw "TODO: reconstruct 0x2d5cff0";
}
// XP2 pending 0x2d5d050
void GameCore::WorldBuilder::Command::Manager::Initialize() {
    throw "TODO: reconstruct 0x2d5d050";
}
// XP2 pending 0x2d5d030
void GameCore::WorldBuilder::Command::Manager::Uninitialize() {
    throw "TODO: reconstruct 0x2d5d030";
}
// XP2 pending 0x2d61550
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetTerrain, GameCore::TerrainTypes &, GameCore::ContinentTypes &, GameCore::Map::Plot::Instance *&>(GameCore::TerrainTypes & args, GameCore::ContinentTypes & args, GameCore::Map::Plot::Instance *& args) {
    throw "TODO: reconstruct 0x2d61550";
}
// XP2 pending 0x2d61680
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetTerrain, GameCore::TerrainTypes, GameCore::ContinentTypes &, GameCore::Map::Plot::Instance *&>(GameCore::TerrainTypes && args, GameCore::ContinentTypes & args, GameCore::Map::Plot::Instance *& args) {
    throw "TODO: reconstruct 0x2d61680";
}
// XP2 pending 0x2d617b0
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetFeature, GameCore::FeatureTypes &, GameCore::DirectionTypes &, GameCore::Map::Plot::Instance *&>(GameCore::FeatureTypes & args, GameCore::DirectionTypes & args, GameCore::Map::Plot::Instance *& args) {
    throw "TODO: reconstruct 0x2d617b0";
}
// XP2 pending 0x2d618f0
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetImprovement, GameCore::ImprovementTypes &, GameCore::PlayerTypes &, GameCore::Map::Plot::Instance *&>(GameCore::ImprovementTypes & args, GameCore::PlayerTypes & args, GameCore::Map::Plot::Instance *& args) {
    throw "TODO: reconstruct 0x2d618f0";
}
// XP2 pending 0x2d61a20
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetResource, GameCore::ResourceTypes &, int &, GameCore::Map::Plot::Instance *&>(GameCore::ResourceTypes & args, int & args, GameCore::Map::Plot::Instance *& args) {
    throw "TODO: reconstruct 0x2d61a20";
}
// XP2 pending 0x2d61b50
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetRoute, GameCore::RouteTypes &, bool &, GameCore::Map::Plot::Instance *&>(GameCore::RouteTypes & args, bool & args, GameCore::Map::Plot::Instance *& args) {
    throw "TODO: reconstruct 0x2d61b50";
}
// XP2 pending 0x2d61c80
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandEditRiver, bool &, GameCore::DirectionTypes &, GameCore::Map::Plot::Instance *&>(bool & args, GameCore::DirectionTypes & args, GameCore::Map::Plot::Instance *& args) {
    throw "TODO: reconstruct 0x2d61c80";
}
// XP2 pending 0x2d61db0
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandEditCliff, bool &, GameCore::DirectionTypes &, GameCore::Map::Plot::Instance *&>(bool & args, GameCore::DirectionTypes & args, GameCore::Map::Plot::Instance *& args) {
    throw "TODO: reconstruct 0x2d61db0";
}
// XP2 pending 0x2d61f00
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetRevealed, bool &, GameCore::PlayerTypes &, const GameCore::PlotCoord &>(bool & args, GameCore::PlayerTypes & args, const GameCore::PlotCoord & args) {
    throw "TODO: reconstruct 0x2d61f00";
}
// XP2 pending 0x2d62030
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetRevealed, bool &, GameCore::PlayerTypes &, GameCore::PlotCoord>(bool & args, GameCore::PlayerTypes & args, GameCore::PlotCoord && args) {
    throw "TODO: reconstruct 0x2d62030";
}
// XP2 pending 0x2d6e6f0
bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Player::CommandSetStartPos, const GameCore::PlotCoord &, GameCore::Map::StartPosInfo>(const GameCore::PlotCoord & args, GameCore::Map::StartPosInfo && args) {
    throw "TODO: reconstruct 0x2d6e6f0";
}
// XP2 pending 0x2d5d090
void GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::InstancePtr pkInstance) {
    throw "TODO: reconstruct 0x2d5d090";
}
// XP2 pending 0x2d5a660
void GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance * pkInstance) {
    throw "TODO: reconstruct 0x2d5a660";
}
// XP2 pending 0x2d5d150
bool GameCore::WorldBuilder::Command::Manager::CanUndo() {
    throw "TODO: reconstruct 0x2d5d150";
}
// XP2 pending 0x2d5d160
bool GameCore::WorldBuilder::Command::Manager::Undo() {
    throw "TODO: reconstruct 0x2d5d160";
}
// XP2 pending 0x2d5d210
bool GameCore::WorldBuilder::Command::Manager::CanRedo() {
    throw "TODO: reconstruct 0x2d5d210";
}
// XP2 pending 0x2d5d230
bool GameCore::WorldBuilder::Command::Manager::Redo() {
    throw "TODO: reconstruct 0x2d5d230";
}
// XP2 pending 0x2d5d070
void GameCore::WorldBuilder::Command::Manager::ClearUndo() {
    throw "TODO: reconstruct 0x2d5d070";
}
// XP2 pending 0x2d5d060
void GameCore::WorldBuilder::Command::Manager::ClearRedo() {
    throw "TODO: reconstruct 0x2d5d060";
}
// XP2 pending 0x2d5d2f0
void GameCore::WorldBuilder::Command::Manager::StartBlock() {
    throw "TODO: reconstruct 0x2d5d2f0";
}
// XP2 pending 0x2d5d3c0
void GameCore::WorldBuilder::Command::Manager::EndBlock() {
    throw "TODO: reconstruct 0x2d5d3c0";
}
// XP2 pending 0x2d5d430
GameCore::WorldBuilder::Command::Manager & GameCore::WorldBuilder::Command::Manager::GetInstance() {
    throw "TODO: reconstruct 0x2d5d430";
}
#endif // XP2 scaffold
