
#if 0 // XP2 scaffold
// GameCore::AI::InfluenceMap
// XP2 pending 0x2140eb0
GameCore::AI::InfluenceMap::InfluenceMap() {
    throw "TODO: reconstruct 0x2140eb0";
}
// XP2 pending 0x2140fe0
GameCore::AI::InfluenceMap::~InfluenceMap() {
    throw "TODO: reconstruct 0x2140fe0";
}
// XP2 pending 0x21410c0
void GameCore::AI::InfluenceMap::Initialize(GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x21410c0";
}
// XP2 pending 0x2141060
void GameCore::AI::InfluenceMap::Uninitialize() {
    throw "TODO: reconstruct 0x2141060";
}
// XP2 pending 0x2141230
void GameCore::AI::InfluenceMap::UpdateInfluenceMap() {
    throw "TODO: reconstruct 0x2141230";
}
// XP2 pending 0x2141d50
uint GameCore::AI::InfluenceMap::NumCells() const {
    throw "TODO: reconstruct 0x2141d50";
}
// XP2 pending 0x2141d60
int GameCore::AI::InfluenceMap::GetInfluence(int index) const {
    throw "TODO: reconstruct 0x2141d60";
}
// XP2 pending 0x2141db0
int GameCore::AI::InfluenceMap::GetInfluence(const GameCore::PlotCoord & plot) const {
    throw "TODO: reconstruct 0x2141db0";
}
// XP2 pending 0x2141de0
int GameCore::AI::InfluenceMap::GetReligiousInfluence(int index) const {
    throw "TODO: reconstruct 0x2141de0";
}
// XP2 pending 0x2141e30
const GameCore::Map::Plot::Instance * GameCore::AI::InfluenceMap::GetSafestMovePlotFor(GameCore::Unit::Instance * unit, GameCore::FixedPoint range, const GameCore::AI::InfluenceMap::LocationVector * excludedPlots, bool canSwap, GameCore::PlotCoord goal, int needMovesLeft) const {
    throw "TODO: reconstruct 0x2141e30";
}
// XP2 pending 0x2708950
const short * GameCore::AI::InfluenceMap::front() const {
    throw "TODO: reconstruct 0x2708950";
}
// XP2 pending 0x21411b0
void GameCore::AI::InfluenceMap::Allocate() {
    throw "TODO: reconstruct 0x21411b0";
}
// XP2 pending 0x2141bf0
bool GameCore::AI::InfluenceMap::ShouldIgnorePlayer(const GameCore::Player::Instance & player) const {
    throw "TODO: reconstruct 0x2141bf0";
}
// XP2 pending 0x2141c10
bool GameCore::AI::InfluenceMap::ShouldIgnoreUnit(const GameCore::Unit::Instance & unit) const {
    throw "TODO: reconstruct 0x2141c10";
}
// XP2 pending 0x2142490
bool GameCore::AI::InfluenceMap::ShouldIgnoreCity(const GameCore::City::Instance & city) const {
    throw "TODO: reconstruct 0x2142490";
}
// XP2 pending 0x2141c80
bool GameCore::AI::InfluenceMap::ShouldIgnoreDistrict(const GameCore::District::Instance & district) const {
    throw "TODO: reconstruct 0x2141c80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitInfluenceJob
// XP2 pending 0x21434a0
GameCore::AI::UnitInfluenceJob::~UnitInfluenceJob() {
    throw "TODO: reconstruct 0x21434a0";
}
// XP2 pending 0x2145220
GameCore::AI::UnitInfluenceJob::UnitInfluenceJob(GameCore::AI::UnitInfluenceJob &&) {
    throw "TODO: reconstruct 0x2145220";
}
// XP2 pending 0x2142af0
GameCore::AI::UnitInfluenceJob::UnitInfluenceJob() {
    throw "TODO: reconstruct 0x2142af0";
}
// XP2 pending 0x2142b20
void GameCore::AI::UnitInfluenceJob::Intialize(GameCore::PlayerTypes eForPlayer, GameCore::AI::UnitVector * paUnits, GameCore::AI::AvailableUnitsVector * paAvailableUnits, GameCore::AI::InfluenceVector * paInfluence, GameCore::AI::InfluenceVector * paReligiousInfluence, Platform::CriticalSection * pkInfluenceLock) {
    throw "TODO: reconstruct 0x2142b20";
}
// XP2 pending 0x21434c0
void GameCore::AI::UnitInfluenceJob::Execute(const uint32 nThreadID) {
    throw "TODO: reconstruct 0x21434c0";
}
// XP2 pending 0x2142b40
void GameCore::AI::UnitInfluenceJob::ExecuteIndex(uint uiIndex) {
    throw "TODO: reconstruct 0x2142b40";
}
#endif // XP2 scaffold
