
#if 0 // XP2 scaffold
// GameCore::Shared::GameSummaryRepository
// XP2 pending 0x2a25a20
GameCore::Shared::GameSummaryRepository::GameSummaryRepository() {
    throw "TODO: reconstruct 0x2a25a20";
}
// XP2 pending 0x2a25ef0
GameCore::Shared::GameSummaryRepository::~GameSummaryRepository() {
    throw "TODO: reconstruct 0x2a25ef0";
}
// XP2 pending 0x2a25f30
GameCore::Shared::GameSummaryRepository::~GameSummaryRepository() {
    throw "TODO: reconstruct 0x2a25f30";
}
// XP2 pending 0x2d3b5c0
uint GameCore::Shared::GameSummaryRepository::AddDataSet(const char * szName, const char * szLocName, const char * szLocDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType) {
    throw "TODO: reconstruct 0x2d3b5c0";
}
// XP2 pending 0x2d3b780
uint GameCore::Shared::GameSummaryRepository::AddDataSet(std::__1::string name, std::__1::string locName, std::__1::string locDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType) {
    throw "TODO: reconstruct 0x2d3b780";
}
// XP2 pending 0x2d3b920
bool GameCore::Shared::GameSummaryRepository::UpdateDataSetDisplayInfo(uint index, std::__1::string locName) {
    throw "TODO: reconstruct 0x2d3b920";
}
// XP2 pending 0x2d3bb20
bool GameCore::Shared::GameSummaryRepository::UpdateDataSetDisplayInfo(uint index, std::__1::string locName, std::__1::string locDescription) {
    throw "TODO: reconstruct 0x2d3bb20";
}
// XP2 pending 0x2d3ba40
bool GameCore::Shared::GameSummaryRepository::UpdateDataSetDisplayInfo(uint index, std::__1::string locName, std::__1::string locDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType) {
    throw "TODO: reconstruct 0x2d3ba40";
}
// XP2 pending 0x2d3bc20
bool GameCore::Shared::GameSummaryRepository::DeleteDataSet(uint index) {
    throw "TODO: reconstruct 0x2d3bc20";
}
// XP2 pending 0x2d3be80
uint GameCore::Shared::GameSummaryRepository::GetDataSetCount() const {
    throw "TODO: reconstruct 0x2d3be80";
}
// XP2 pending 0x2d3bea0
bool GameCore::Shared::GameSummaryRepository::ResetDataSet(uint index) {
    throw "TODO: reconstruct 0x2d3bea0";
}
// XP2 pending 0x2d3bf00
bool GameCore::Shared::GameSummaryRepository::ClearDataSets() {
    throw "TODO: reconstruct 0x2d3bf00";
}
// XP2 pending 0x2d3bf30
const char * GameCore::Shared::GameSummaryRepository::GetDataSetName(uint index) const {
    throw "TODO: reconstruct 0x2d3bf30";
}
// XP2 pending 0x2d3bf70
const char * GameCore::Shared::GameSummaryRepository::GetDataSetDisplayName(uint index) const {
    throw "TODO: reconstruct 0x2d3bf70";
}
// XP2 pending 0x2d3bfc0
const char * GameCore::Shared::GameSummaryRepository::GetDataSetDisplayDescription(uint index) const {
    throw "TODO: reconstruct 0x2d3bfc0";
}
// XP2 pending 0x2d3c010
bool GameCore::Shared::GameSummaryRepository::GetDataSetVisible(uint index) const {
    throw "TODO: reconstruct 0x2d3c010";
}
// XP2 pending 0x2d3c050
GameCore::Shared::GameSummaryRepository::DataSet GameCore::Shared::GameSummaryRepository::GetDataSetValues(uint index) const {
    throw "TODO: reconstruct 0x2d3c050";
}
// XP2 pending 0x2d3c0b0
bool GameCore::Shared::GameSummaryRepository::HasDataSetValues(uint index) const {
    throw "TODO: reconstruct 0x2d3c0b0";
}
// XP2 pending 0x2d3c0f0
GameCore::Shared::GameSummaryRepository::DataSet GameCore::Shared::GameSummaryRepository::CoalesceDataSet(uint index, uint initialTurn, uint finalTurn) const {
    throw "TODO: reconstruct 0x2d3c0f0";
}
// XP2 pending 0x2d3c490
bool GameCore::Shared::GameSummaryRepository::GetDataSetValue(uint index, uint player, uint turn, GameCore::FixedPoint & value) const {
    throw "TODO: reconstruct 0x2d3c490";
}
// XP2 pending 0x2d3c550
bool GameCore::Shared::GameSummaryRepository::SetDataSetValue(uint index, uint player, uint turn, GameCore::FixedPoint value) {
    throw "TODO: reconstruct 0x2d3c550";
}
// XP2 pending 0x2d3c5e0
bool GameCore::Shared::GameSummaryRepository::AddValueToDataSet(uint index, uint player, uint turn, GameCore::FixedPoint value) {
    throw "TODO: reconstruct 0x2d3c5e0";
}
// XP2 pending 0x2d3c6a0
GameCore::FixedPoint GameCore::Shared::GameSummaryRepository::SumTurnDataForPlayer(uint index, uint player, uint turn) const {
    throw "TODO: reconstruct 0x2d3c6a0";
}
// XP2 pending 0x2d3c740
bool GameCore::Shared::GameSummaryRepository::AddMoment(GameCore::Shared::GameSummaryRepository::Moment kMoment) {
    throw "TODO: reconstruct 0x2d3c740";
}
// XP2 pending 0x2d3c770
bool GameCore::Shared::GameSummaryRepository::ClearMoments() {
    throw "TODO: reconstruct 0x2d3c770";
}
// XP2 pending 0x2d3c7d0
uint GameCore::Shared::GameSummaryRepository::GetMomentCount() const {
    throw "TODO: reconstruct 0x2d3c7d0";
}
// XP2 pending 0x2d3c7f0
bool GameCore::Shared::GameSummaryRepository::GetMoment(uint index, GameCore::Shared::GameSummaryRepository::Moment & message) const {
    throw "TODO: reconstruct 0x2d3c7f0";
}
// XP2 pending 0x2d3c830
bool GameCore::Shared::GameSummaryRepository::GetPlotState(uint turn, uint plotIndex, GameCore::Shared::GameSummaryRepository::PlotState & state) const {
    throw "TODO: reconstruct 0x2d3c830";
}
// XP2 pending 0x2d3c8b0
bool GameCore::Shared::GameSummaryRepository::SetPlotState(uint turn, uint plotIndex, GameCore::Shared::GameSummaryRepository::PlotState state) {
    throw "TODO: reconstruct 0x2d3c8b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Shared::GameSummaryRepository::Moment
// XP2 pending 0x2a26050
GameCore::Shared::GameSummaryRepository::Moment::~Moment() {
    throw "TODO: reconstruct 0x2a26050";
}
// XP2 pending 0x2d3d130
GameCore::Shared::GameSummaryRepository::Moment & GameCore::Shared::GameSummaryRepository::Moment::operator=(const GameCore::Shared::GameSummaryRepository::Moment &) {
    throw "TODO: reconstruct 0x2d3d130";
}
// XP2 pending 0x2d3da40
GameCore::Shared::GameSummaryRepository::Moment::Moment(const GameCore::Shared::GameSummaryRepository::Moment &) {
    throw "TODO: reconstruct 0x2d3da40";
}
// XP2 pending 0x2d3db60
GameCore::Shared::GameSummaryRepository::Moment::Moment(GameCore::Shared::GameSummaryRepository::Moment &&) {
    throw "TODO: reconstruct 0x2d3db60";
}
// XP2 pending 0x2d3b3f0
GameCore::Shared::GameSummaryRepository::Moment::Moment() {
    throw "TODO: reconstruct 0x2d3b3f0";
}
// XP2 pending 0x2d3b420
bool GameCore::Shared::GameSummaryRepository::Moment::operator==(const GameCore::Shared::GameSummaryRepository::Moment & rhs) const {
    throw "TODO: reconstruct 0x2d3b420";
}
// XP2 pending 0x2d3b490
bool GameCore::Shared::GameSummaryRepository::Moment::operator<(const GameCore::Shared::GameSummaryRepository::Moment & rhs) const {
    throw "TODO: reconstruct 0x2d3b490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Shared::GameSummaryRepository::PlotState
// XP2 pending 0x2d3b500
GameCore::Shared::GameSummaryRepository::PlotState::PlotState() {
    throw "TODO: reconstruct 0x2d3b500";
}
// XP2 pending 0x2d3b520
bool GameCore::Shared::GameSummaryRepository::PlotState::operator==(const GameCore::Shared::GameSummaryRepository::PlotState & rhs) const {
    throw "TODO: reconstruct 0x2d3b520";
}
// XP2 pending 0x2d3b570
bool GameCore::Shared::GameSummaryRepository::PlotState::operator<(const GameCore::Shared::GameSummaryRepository::PlotState & rhs) const {
    throw "TODO: reconstruct 0x2d3b570";
}
#endif // XP2 scaffold
