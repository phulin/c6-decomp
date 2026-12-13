
#if 0 // XP2 scaffold
// GameCore::Map::Territory::Builder
// XP2 pending 0x2d1a280
const GameCore::Map::Territory::Builder & GameCore::Map::Territory::Builder::Get() {
    throw "TODO: reconstruct 0x2d1a280";
}
// XP2 pending 0x2d1a2a0
const GameCore::Map::Territory::Builder & GameCore::Map::Territory::Builder::Get(const GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2d1a2a0";
}
// XP2 pending 0x2d1a2c0
const GameCore::Map::Territory::Builder & GameCore::Map::Territory::Builder::Get(const GameCore::Map::IInstance & kParent) {
    throw "TODO: reconstruct 0x2d1a2c0";
}
// XP2 pending 0x2d1a2e0
GameCore::Map::Territory::Builder & GameCore::Map::Territory::Builder::Edit() {
    throw "TODO: reconstruct 0x2d1a2e0";
}
// XP2 pending 0x2d1a300
GameCore::Map::Territory::Builder & GameCore::Map::Territory::Builder::Edit(GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2d1a300";
}
// XP2 pending 0x2d1a320
GameCore::Map::Territory::Builder & GameCore::Map::Territory::Builder::Edit(GameCore::Map::IInstance & kParent) {
    throw "TODO: reconstruct 0x2d1a320";
}
// XP2 pending 0x2d1a340
void GameCore::Map::Territory::Builder::RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    throw "TODO: reconstruct 0x2d1a340";
}
// XP2 pending 0x2d1a3b0
GameCore::Map::Territory::Builder * GameCore::Map::Territory::Builder::CreateComponent(GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2d1a3b0";
}
// XP2 pending 0x2d1bf00
const GameCore::Map::Instance & GameCore::Map::Territory::Builder::GetParent() const {
    throw "TODO: reconstruct 0x2d1bf00";
}
// XP2 pending 0x2d1bf30
GameCore::Map::Instance & GameCore::Map::Territory::Builder::EditParent() {
    throw "TODO: reconstruct 0x2d1bf30";
}
// XP2 pending 0x2d1a430
GameCore::Map::Territory::Builder::Builder(GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2d1a430";
}
// XP2 pending 0x2d1a480
GameCore::Map::Territory::Builder::~Builder() {
    throw "TODO: reconstruct 0x2d1a480";
}
// XP2 pending 0x2d1a4c0
GameCore::Map::Territory::Builder::~Builder() {
    throw "TODO: reconstruct 0x2d1a4c0";
}
// XP2 pending 0x2d1a4e0
void GameCore::Map::Territory::Builder::Initialize(GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2d1a4e0";
}
// XP2 pending 0x2d1a8f0
void GameCore::Map::Territory::Builder::Uninitialize() {
    throw "TODO: reconstruct 0x2d1a8f0";
}
// XP2 pending 0x2d1a900
void GameCore::Map::Territory::Builder::Reset() {
    throw "TODO: reconstruct 0x2d1a900";
}
// XP2 pending 0x2d1a910
void GameCore::Map::Territory::Builder::Recalculate() {
    throw "TODO: reconstruct 0x2d1a910";
}
// XP2 pending 0x2d1a940
void GameCore::Map::Territory::Builder::Calculate() {
    throw "TODO: reconstruct 0x2d1a940";
}
// XP2 pending 0x2d1abc0
void GameCore::Map::Territory::Builder::BuildBodiesOfWater() {
    throw "TODO: reconstruct 0x2d1abc0";
}
// XP2 pending 0x2d1b300
void GameCore::Map::Territory::Builder::AddPlotToTerritory(GameCore::Map::Territory::Container * pContainer, GameCore::Map::Territory::Instance * pTerritory, GameCore::PlotCoord kPlotCoord) const {
    throw "TODO: reconstruct 0x2d1b300";
}
// XP2 pending 0x2d1a770
int GameCore::Map::Territory::Builder::TerritoryValid(GameCore::Pathfinder::WorkingNode * parent, GameCore::Pathfinder::WorkingNode * node, int data, const void * pointer, GameCore::Pathfinder::Instance * finder) {
    throw "TODO: reconstruct 0x2d1a770";
}
// XP2 pending 0x2d1a830
int GameCore::Map::Territory::Builder::JoinTerritory(GameCore::Pathfinder::WorkingNode * parent, GameCore::Pathfinder::WorkingNode * node, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder) {
    throw "TODO: reconstruct 0x2d1a830";
}
// XP2 pending 0x2d1a730
int GameCore::Map::Territory::Builder::PathDest(int iToX, int iToY, const void * pointer, GameCore::Pathfinder::Instance * pkFinder) {
    throw "TODO: reconstruct 0x2d1a730";
}
// XP2 pending 0x2d1a8b0
void GameCore::Map::Territory::Builder::OnMapGenerationComplete(GameCore::Configuration::MapSourceTypes eSourceType) {
    throw "TODO: reconstruct 0x2d1a8b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Territory::OceanSplitter
// XP2 pending 0x2d1bfc0
GameCore::Map::Territory::OceanSplitter::OceanSplitter(GameCore::Map::Territory::Builder * pBuilder) {
    throw "TODO: reconstruct 0x2d1bfc0";
}
// XP2 pending 0x2d1cca0
GameCore::Map::Territory::OceanSplitter::~OceanSplitter() {
    throw "TODO: reconstruct 0x2d1cca0";
}
// XP2 pending 0x2d1c140
bool GameCore::Map::Territory::OceanSplitter::SubdivideLandmassIntoTerritories(int iLandmassID) {
    throw "TODO: reconstruct 0x2d1c140";
}
// XP2 pending 0x2d1d1b0
uint GameCore::Map::Territory::OceanSplitter::AppendFloodfillSeedLocationsFromMarkBoundary(uint nStartPosition, uint8 mFirstMark, uint8 mSecondMark, GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mMark) {
    throw "TODO: reconstruct 0x2d1d1b0";
}
// XP2 pending 0x2d1d600
void GameCore::Map::Territory::OceanSplitter::SetFloodfillSeedLocation(uint nPosition, HEXVec_i hiSeed, GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mMark) {
    throw "TODO: reconstruct 0x2d1d600";
}
// XP2 pending 0x2d1d660
uint GameCore::Map::Territory::OceanSplitter::ExecuteFloodfill(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint nSeedLocations, uint8 mOld) {
    throw "TODO: reconstruct 0x2d1d660";
}
// XP2 pending 0x2d1d390
uint GameCore::Map::Territory::OceanSplitter::ExecuteFloodfillWithRange(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint nSeedLocations, int iMaxDistance, uint8 mOld) {
    throw "TODO: reconstruct 0x2d1d390";
}
// XP2 pending 0x2d1db60
uint GameCore::Map::Territory::OceanSplitter::FindSingularPoints(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint nSeedLocations, uint8 mOld) {
    throw "TODO: reconstruct 0x2d1db60";
}
// XP2 pending 0x2d1d540
bool GameCore::Map::Territory::OceanSplitter::FindMark(HEXVec_i & hOut, const GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mMark) {
    throw "TODO: reconstruct 0x2d1d540";
}
// XP2 pending 0x2d1da10
uint GameCore::Map::Territory::OceanSplitter::CountMark(const GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint mMark) {
    throw "TODO: reconstruct 0x2d1da10";
}
// XP2 pending 0x2d1d160
void GameCore::Map::Territory::OceanSplitter::CopyMarkGrid(GameCore::Map::Territory::OceanSplitter::MarkGrid & kDst, GameCore::Map::Territory::OceanSplitter::MarkGrid & kSrc) {
    throw "TODO: reconstruct 0x2d1d160";
}
// XP2 pending 0x2d1d950
uint GameCore::Map::Territory::OceanSplitter::ReplaceMark(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mOldMark, uint8 mNewMark) {
    throw "TODO: reconstruct 0x2d1d950";
}
// XP2 pending 0x2d1d820
void GameCore::Map::Territory::OceanSplitter::BuildTerritoryFromMark(const GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mMark, bool bIsSea) {
    throw "TODO: reconstruct 0x2d1d820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Territory::OceanSplitter::FloodFillNode
// XP2 pending 0x2d1d050
GameCore::Map::Territory::OceanSplitter::FloodFillNode::FloodFillNode() {
    throw "TODO: reconstruct 0x2d1d050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Territory::OceanSplitter::MarkData
// XP2 pending 0x2d1cf70
GameCore::Map::Territory::OceanSplitter::MarkData::MarkData() {
    throw "TODO: reconstruct 0x2d1cf70";
}
// XP2 pending 0x2d1d090
GameCore::Map::Territory::OceanSplitter::MarkData::MarkData(uint8 m) {
    throw "TODO: reconstruct 0x2d1d090";
}
#endif // XP2 scaffold
