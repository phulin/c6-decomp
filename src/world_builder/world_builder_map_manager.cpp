
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::BaseCommand
// XP2 pending 0x2d62310
GameCore::WorldBuilder::Map::BaseCommand::~BaseCommand() {
    throw "TODO: reconstruct 0x2d62310";
}
// XP2 pending 0x2d5eb00
GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type eType, int iPlotIndex) {
    throw "TODO: reconstruct 0x2d5eb00";
}
// XP2 pending 0x2d5eb30
GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type eType, const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x2d5eb30";
}
// XP2 pending 0x2d5eb60
GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type eType, GameCore::Map::Plot::Instance * pkPlot) {
    throw "TODO: reconstruct 0x2d5eb60";
}
// XP2 pending 0x2d5eb90
GameCore::Map::Plot::Instance * GameCore::WorldBuilder::Map::BaseCommand::GetPlot() {
    throw "TODO: reconstruct 0x2d5eb90";
}
// XP2 pending 0x2d5ebb0
const GameCore::Map::Plot::Instance * GameCore::WorldBuilder::Map::BaseCommand::GetPlot() const {
    throw "TODO: reconstruct 0x2d5ebb0";
}
// XP2 pending 0x2d5ebd0
bool GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const {
    throw "TODO: reconstruct 0x2d5ebd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandEditCliff
// XP2 pending 0x2d622b0
GameCore::WorldBuilder::Map::CommandEditCliff::~CommandEditCliff() {
    throw "TODO: reconstruct 0x2d622b0";
}
// XP2 pending 0x2d5fcf0
GameCore::WorldBuilder::Map::CommandEditCliff::CommandEditCliff(bool bAdd, GameCore::DirectionTypes eSide, GameCore::Map::Plot::Instance * pkPlot) {
    throw "TODO: reconstruct 0x2d5fcf0";
}
// XP2 pending 0x2d622d0
uint GameCore::WorldBuilder::Map::CommandEditCliff::GetType() const {
    throw "TODO: reconstruct 0x2d622d0";
}
// XP2 pending 0x2d5fd30
const char * GameCore::WorldBuilder::Map::CommandEditCliff::GetName() const {
    throw "TODO: reconstruct 0x2d5fd30";
}
// XP2 pending 0x2d5fdd0
bool GameCore::WorldBuilder::Map::CommandEditCliff::CanUndo() const {
    throw "TODO: reconstruct 0x2d5fdd0";
}
// XP2 pending 0x2d5fde0
bool GameCore::WorldBuilder::Map::CommandEditCliff::Undo() {
    throw "TODO: reconstruct 0x2d5fde0";
}
// XP2 pending 0x2d5fd40
bool GameCore::WorldBuilder::Map::CommandEditCliff::CanRedo() const {
    throw "TODO: reconstruct 0x2d5fd40";
}
// XP2 pending 0x2d5fd50
bool GameCore::WorldBuilder::Map::CommandEditCliff::Redo() {
    throw "TODO: reconstruct 0x2d5fd50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandEditRiver
// XP2 pending 0x2d62280
GameCore::WorldBuilder::Map::CommandEditRiver::~CommandEditRiver() {
    throw "TODO: reconstruct 0x2d62280";
}
// XP2 pending 0x2d5f480
GameCore::WorldBuilder::Map::CommandEditRiver::CommandEditRiver(bool bAdd, GameCore::DirectionTypes eSide, GameCore::Map::Plot::Instance * pkPlot) {
    throw "TODO: reconstruct 0x2d5f480";
}
// XP2 pending 0x2d622a0
uint GameCore::WorldBuilder::Map::CommandEditRiver::GetType() const {
    throw "TODO: reconstruct 0x2d622a0";
}
// XP2 pending 0x2d5f4c0
const char * GameCore::WorldBuilder::Map::CommandEditRiver::GetName() const {
    throw "TODO: reconstruct 0x2d5f4c0";
}
// XP2 pending 0x2d5fc50
bool GameCore::WorldBuilder::Map::CommandEditRiver::CanUndo() const {
    throw "TODO: reconstruct 0x2d5fc50";
}
// XP2 pending 0x2d5fc60
bool GameCore::WorldBuilder::Map::CommandEditRiver::Undo() {
    throw "TODO: reconstruct 0x2d5fc60";
}
// XP2 pending 0x2d5f4d0
bool GameCore::WorldBuilder::Map::CommandEditRiver::CanRedo() const {
    throw "TODO: reconstruct 0x2d5f4d0";
}
// XP2 pending 0x2d5f4e0
bool GameCore::WorldBuilder::Map::CommandEditRiver::Redo() {
    throw "TODO: reconstruct 0x2d5f4e0";
}
// XP2 pending 0x2d5f7e0
GameCore::WorldBuilder::Map::CommandEditRiver::ResultCode GameCore::WorldBuilder::Map::CommandEditRiver::CanAddRiver(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eSide, GameCore::WorldBuilder::Map::EdgeIndices * paNeighboringEdges) {
    throw "TODO: reconstruct 0x2d5f7e0";
}
// XP2 pending 0x2d5fa90
GameCore::WorldBuilder::Map::CommandEditRiver::ResultCode GameCore::WorldBuilder::Map::CommandEditRiver::CanRemoveRiver(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eSide) {
    throw "TODO: reconstruct 0x2d5fa90";
}
// XP2 pending 0x2d5fad0
GameCore::FlowDirectionTypes GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const {
    throw "TODO: reconstruct 0x2d5fad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandSetFeature
// XP2 pending 0x2d62190
GameCore::WorldBuilder::Map::CommandSetFeature::~CommandSetFeature() {
    throw "TODO: reconstruct 0x2d62190";
}
// XP2 pending 0x2d621c0
GameCore::WorldBuilder::Map::CommandSetFeature::~CommandSetFeature() {
    throw "TODO: reconstruct 0x2d621c0";
}
// XP2 pending 0x2d621e0
uint GameCore::WorldBuilder::Map::CommandSetFeature::GetType() const {
    throw "TODO: reconstruct 0x2d621e0";
}
// XP2 pending 0x2d5edc0
GameCore::WorldBuilder::Map::CommandSetFeature::CommandSetFeature(GameCore::FeatureTypes eFeatureType, GameCore::Map::Plot::Instance * pkPlot) {
    throw "TODO: reconstruct 0x2d5edc0";
}
// XP2 pending 0x2d5ee40
GameCore::WorldBuilder::Map::CommandSetFeature::CommandSetFeature(GameCore::FeatureTypes eFeatureType, GameCore::DirectionTypes eDirection, GameCore::Map::Plot::Instance * pkPlot) {
    throw "TODO: reconstruct 0x2d5ee40";
}
// XP2 pending 0x2d5eec0
const char * GameCore::WorldBuilder::Map::CommandSetFeature::GetName() const {
    throw "TODO: reconstruct 0x2d5eec0";
}
// XP2 pending 0x2d5f060
bool GameCore::WorldBuilder::Map::CommandSetFeature::CanUndo() const {
    throw "TODO: reconstruct 0x2d5f060";
}
// XP2 pending 0x2d5f070
bool GameCore::WorldBuilder::Map::CommandSetFeature::Undo() {
    throw "TODO: reconstruct 0x2d5f070";
}
// XP2 pending 0x2d5eed0
bool GameCore::WorldBuilder::Map::CommandSetFeature::CanRedo() const {
    throw "TODO: reconstruct 0x2d5eed0";
}
// XP2 pending 0x2d5eee0
bool GameCore::WorldBuilder::Map::CommandSetFeature::Redo() {
    throw "TODO: reconstruct 0x2d5eee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandSetImprovement
// XP2 pending 0x2d621f0
GameCore::WorldBuilder::Map::CommandSetImprovement::~CommandSetImprovement() {
    throw "TODO: reconstruct 0x2d621f0";
}
// XP2 pending 0x2d62210
uint GameCore::WorldBuilder::Map::CommandSetImprovement::GetType() const {
    throw "TODO: reconstruct 0x2d62210";
}
// XP2 pending 0x2d5f1a0
GameCore::WorldBuilder::Map::CommandSetImprovement::CommandSetImprovement(GameCore::ImprovementTypes eImprovementType, GameCore::PlayerTypes eOwner, GameCore::Map::Plot::Instance * pkPlot) {
    throw "TODO: reconstruct 0x2d5f1a0";
}
// XP2 pending 0x2d5f1e0
const char * GameCore::WorldBuilder::Map::CommandSetImprovement::GetName() const {
    throw "TODO: reconstruct 0x2d5f1e0";
}
// XP2 pending 0x2d5f210
bool GameCore::WorldBuilder::Map::CommandSetImprovement::CanUndo() const {
    throw "TODO: reconstruct 0x2d5f210";
}
// XP2 pending 0x2d5f220
bool GameCore::WorldBuilder::Map::CommandSetImprovement::Undo() {
    throw "TODO: reconstruct 0x2d5f220";
}
// XP2 pending 0x2d5f1f0
bool GameCore::WorldBuilder::Map::CommandSetImprovement::CanRedo() const {
    throw "TODO: reconstruct 0x2d5f1f0";
}
// XP2 pending 0x2d5f200
bool GameCore::WorldBuilder::Map::CommandSetImprovement::Redo() {
    throw "TODO: reconstruct 0x2d5f200";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandSetResource
// XP2 pending 0x2d62220
GameCore::WorldBuilder::Map::CommandSetResource::~CommandSetResource() {
    throw "TODO: reconstruct 0x2d62220";
}
// XP2 pending 0x2d62240
uint GameCore::WorldBuilder::Map::CommandSetResource::GetType() const {
    throw "TODO: reconstruct 0x2d62240";
}
// XP2 pending 0x2d5f290
GameCore::WorldBuilder::Map::CommandSetResource::CommandSetResource(GameCore::ResourceTypes eResourceType, int iAmount, GameCore::Map::Plot::Instance * pkPlot) {
    throw "TODO: reconstruct 0x2d5f290";
}
// XP2 pending 0x2d5f2d0
const char * GameCore::WorldBuilder::Map::CommandSetResource::GetName() const {
    throw "TODO: reconstruct 0x2d5f2d0";
}
// XP2 pending 0x2d5f300
bool GameCore::WorldBuilder::Map::CommandSetResource::CanUndo() const {
    throw "TODO: reconstruct 0x2d5f300";
}
// XP2 pending 0x2d5f310
bool GameCore::WorldBuilder::Map::CommandSetResource::Undo() {
    throw "TODO: reconstruct 0x2d5f310";
}
// XP2 pending 0x2d5f2e0
bool GameCore::WorldBuilder::Map::CommandSetResource::CanRedo() const {
    throw "TODO: reconstruct 0x2d5f2e0";
}
// XP2 pending 0x2d5f2f0
bool GameCore::WorldBuilder::Map::CommandSetResource::Redo() {
    throw "TODO: reconstruct 0x2d5f2f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandSetRevealed
// XP2 pending 0x2d622e0
GameCore::WorldBuilder::Map::CommandSetRevealed::~CommandSetRevealed() {
    throw "TODO: reconstruct 0x2d622e0";
}
// XP2 pending 0x2d5fdf0
GameCore::WorldBuilder::Map::CommandSetRevealed::CommandSetRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x2d5fdf0";
}
// XP2 pending 0x2d62300
uint GameCore::WorldBuilder::Map::CommandSetRevealed::GetType() const {
    throw "TODO: reconstruct 0x2d62300";
}
// XP2 pending 0x2d5fe30
const char * GameCore::WorldBuilder::Map::CommandSetRevealed::GetName() const {
    throw "TODO: reconstruct 0x2d5fe30";
}
// XP2 pending 0x2d5fec0
bool GameCore::WorldBuilder::Map::CommandSetRevealed::CanUndo() const {
    throw "TODO: reconstruct 0x2d5fec0";
}
// XP2 pending 0x2d5fed0
bool GameCore::WorldBuilder::Map::CommandSetRevealed::Undo() {
    throw "TODO: reconstruct 0x2d5fed0";
}
// XP2 pending 0x2d5fe40
bool GameCore::WorldBuilder::Map::CommandSetRevealed::CanRedo() const {
    throw "TODO: reconstruct 0x2d5fe40";
}
// XP2 pending 0x2d5fe50
bool GameCore::WorldBuilder::Map::CommandSetRevealed::Redo() {
    throw "TODO: reconstruct 0x2d5fe50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandSetRoute
// XP2 pending 0x2d62250
GameCore::WorldBuilder::Map::CommandSetRoute::~CommandSetRoute() {
    throw "TODO: reconstruct 0x2d62250";
}
// XP2 pending 0x2d5f380
GameCore::WorldBuilder::Map::CommandSetRoute::CommandSetRoute(GameCore::RouteTypes eRoute, bool bPillaged, GameCore::Map::Plot::Instance * pkPlot) {
    throw "TODO: reconstruct 0x2d5f380";
}
// XP2 pending 0x2d62270
uint GameCore::WorldBuilder::Map::CommandSetRoute::GetType() const {
    throw "TODO: reconstruct 0x2d62270";
}
// XP2 pending 0x2d5f3c0
const char * GameCore::WorldBuilder::Map::CommandSetRoute::GetName() const {
    throw "TODO: reconstruct 0x2d5f3c0";
}
// XP2 pending 0x2d5f460
bool GameCore::WorldBuilder::Map::CommandSetRoute::CanUndo() const {
    throw "TODO: reconstruct 0x2d5f460";
}
// XP2 pending 0x2d5f470
bool GameCore::WorldBuilder::Map::CommandSetRoute::Undo() {
    throw "TODO: reconstruct 0x2d5f470";
}
// XP2 pending 0x2d5f3d0
bool GameCore::WorldBuilder::Map::CommandSetRoute::CanRedo() const {
    throw "TODO: reconstruct 0x2d5f3d0";
}
// XP2 pending 0x2d5f3e0
bool GameCore::WorldBuilder::Map::CommandSetRoute::Redo() {
    throw "TODO: reconstruct 0x2d5f3e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandSetTerrain
// XP2 pending 0x2d62160
GameCore::WorldBuilder::Map::CommandSetTerrain::~CommandSetTerrain() {
    throw "TODO: reconstruct 0x2d62160";
}
// XP2 pending 0x2d62180
uint GameCore::WorldBuilder::Map::CommandSetTerrain::GetType() const {
    throw "TODO: reconstruct 0x2d62180";
}
// XP2 pending 0x2d5ebf0
GameCore::WorldBuilder::Map::CommandSetTerrain::CommandSetTerrain(GameCore::TerrainTypes eTerrainType, GameCore::ContinentTypes eContinentType, GameCore::Map::Plot::Instance * pkPlot) {
    throw "TODO: reconstruct 0x2d5ebf0";
}
// XP2 pending 0x2d5ec20
const char * GameCore::WorldBuilder::Map::CommandSetTerrain::GetName() const {
    throw "TODO: reconstruct 0x2d5ec20";
}
// XP2 pending 0x2d5ec50
bool GameCore::WorldBuilder::Map::CommandSetTerrain::CanUndo() const {
    throw "TODO: reconstruct 0x2d5ec50";
}
// XP2 pending 0x2d5ec60
bool GameCore::WorldBuilder::Map::CommandSetTerrain::Undo() {
    throw "TODO: reconstruct 0x2d5ec60";
}
// XP2 pending 0x2d5ec30
bool GameCore::WorldBuilder::Map::CommandSetTerrain::CanRedo() const {
    throw "TODO: reconstruct 0x2d5ec30";
}
// XP2 pending 0x2d5ec40
bool GameCore::WorldBuilder::Map::CommandSetTerrain::Redo() {
    throw "TODO: reconstruct 0x2d5ec40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::Manager
// XP2 pending 0x2d5fee0
GameCore::WorldBuilder::Map::Manager::Manager() {
    throw "TODO: reconstruct 0x2d5fee0";
}
// XP2 pending 0x2d5ff10
GameCore::WorldBuilder::Map::Manager::~Manager() {
    throw "TODO: reconstruct 0x2d5ff10";
}
// XP2 pending 0x2d5ff30
void GameCore::WorldBuilder::Map::Manager::Initialize() {
    throw "TODO: reconstruct 0x2d5ff30";
}
// XP2 pending 0x2d600a0
void GameCore::WorldBuilder::Map::Manager::Uninitialize() {
    throw "TODO: reconstruct 0x2d600a0";
}
// XP2 pending 0x2d600b0
bool GameCore::WorldBuilder::Map::Manager::SetTerrain(GameCore::TerrainTypes eTerrainType, const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x2d600b0";
}
// XP2 pending 0x2d60610
bool GameCore::WorldBuilder::Map::Manager::SetContinent(GameCore::ContinentTypes eContinentType, const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x2d60610";
}
// XP2 pending 0x2d606f0
bool GameCore::WorldBuilder::Map::Manager::SetFeature(GameCore::FeatureTypes eFeatureType, GameCore::DirectionTypes eFeatureDirection, const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x2d606f0";
}
// XP2 pending 0x2d60830
bool GameCore::WorldBuilder::Map::Manager::SetResource(GameCore::ResourceTypes eResourceType, int iAmount, const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x2d60830";
}
// XP2 pending 0x2d60740
bool GameCore::WorldBuilder::Map::Manager::SetImprovement(GameCore::ImprovementTypes eImprovementType, GameCore::PlayerTypes eOwner, const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x2d60740";
}
// XP2 pending 0x2d60880
bool GameCore::WorldBuilder::Map::Manager::SetRoute(GameCore::RouteTypes eRouteType, bool bPillaged, const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x2d60880";
}
// XP2 pending 0x2d60320
GameCore::WorldBuilder::Command::IResultCode GameCore::WorldBuilder::Map::Manager::EditRiver(bool bAdd, const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eEdge, bool bForceOperation) {
    throw "TODO: reconstruct 0x2d60320";
}
// XP2 pending 0x2d60920
bool GameCore::WorldBuilder::Map::Manager::DoesPlotBorderRiver(const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x2d60920";
}
// XP2 pending 0x2d604a0
bool GameCore::WorldBuilder::Map::Manager::EditCliff(bool bAdd, const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eEdge, bool bForceOperation) {
    throw "TODO: reconstruct 0x2d604a0";
}
// XP2 pending 0x2d60a60
bool GameCore::WorldBuilder::Map::Manager::SetRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x2d60a60";
}
// XP2 pending 0x2d60ae0
bool GameCore::WorldBuilder::Map::Manager::SetRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer, const GameCore::WorldBuilder::Map::PlotIndicies & kPlots) {
    throw "TODO: reconstruct 0x2d60ae0";
}
// XP2 pending 0x2d60c00
bool GameCore::WorldBuilder::Map::Manager::SetAllRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x2d60c00";
}
// XP2 pending 0x2d60d20
void GameCore::WorldBuilder::Map::Manager::SetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType, const char * pszName, Data::TypedVariant && kValue) {
    throw "TODO: reconstruct 0x2d60d20";
}
// XP2 pending 0x2d60da0
void GameCore::WorldBuilder::Map::Manager::SetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType, GameCore::WorldBuilder::ValueEntry && kValue) {
    throw "TODO: reconstruct 0x2d60da0";
}
// XP2 pending 0x2d60e40
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::Map::Manager::GetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType) {
    throw "TODO: reconstruct 0x2d60e40";
}
// XP2 pending 0x2d60ea0
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::Map::Manager::GetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType, const char * pszName) {
    throw "TODO: reconstruct 0x2d60ea0";
}
// XP2 pending 0x2d60d10
GameCore::WorldBuilder::Map::Manager & GameCore::WorldBuilder::Map::Manager::GetInstance() {
    throw "TODO: reconstruct 0x2d60d10";
}
// XP2 pending 0x2d66f60
const GameCore::WorldBuilder::ChangedObjects & GameCore::WorldBuilder::Map::Manager::GetChangedObjects() const {
    throw "TODO: reconstruct 0x2d66f60";
}
// XP2 pending 0x2d5ed20
void GameCore::WorldBuilder::Map::Manager::OnContinentTypeEdited(int iPlotID, GameCore::ContinentTypes eContinentType) {
    throw "TODO: reconstruct 0x2d5ed20";
}
// XP2 pending 0x2d60e00
GameCore::WorldBuilder::Map::PlotValueHandler * GameCore::WorldBuilder::Map::Manager::FindValueHandler(uint uiType) {
    throw "TODO: reconstruct 0x2d60e00";
}
// XP2 pending 0x2d60020
void GameCore::WorldBuilder::Map::Manager::RegisterValueHandler(uint uiType, GameCore::WorldBuilder::Map::PlotValueHandler * pkHandler) {
    throw "TODO: reconstruct 0x2d60020";
}
// XP2 pending 0x2d5ffc0
void GameCore::WorldBuilder::Map::Manager::ClearValueHandlers() {
    throw "TODO: reconstruct 0x2d5ffc0";
}
#endif // XP2 scaffold
