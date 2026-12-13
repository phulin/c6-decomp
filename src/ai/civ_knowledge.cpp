
#if 0 // XP2 scaffold
// GameCore::AI::ArmyKnowledge
// XP2 pending 0x21b1010
GameCore::AI::ArmyKnowledge & GameCore::AI::ArmyKnowledge::operator=(const GameCore::AI::ArmyKnowledge &) {
    throw "TODO: reconstruct 0x21b1010";
}
// XP2 pending 0x1ffec30
GameCore::AI::ArmyKnowledge::ArmyKnowledge() {
    throw "TODO: reconstruct 0x1ffec30";
}
// XP2 pending 0x1ffec40
GameCore::AI::ArmyKnowledge::~ArmyKnowledge() {
    throw "TODO: reconstruct 0x1ffec40";
}
// XP2 pending 0x1ffec50
void GameCore::AI::ArmyKnowledge::Initialize() {
    throw "TODO: reconstruct 0x1ffec50";
}
// XP2 pending 0x1ffec70
void GameCore::AI::ArmyKnowledge::Uninitialize() {
    throw "TODO: reconstruct 0x1ffec70";
}
// XP2 pending 0x1ffec80
void GameCore::AI::ArmyKnowledge::IncrementTurn() {
    throw "TODO: reconstruct 0x1ffec80";
}
// XP2 pending 0x1ffed10
void GameCore::AI::ArmyKnowledge::AddUnit(GameCore::UnitTypes unit, const GameCore::PlotCoord & location, uint damage, GameCore::MilitaryFormationTypes formation, GameCore::IDType unitId) {
    throw "TODO: reconstruct 0x1ffed10";
}
// XP2 pending 0x1ffeee0
int GameCore::AI::ArmyKnowledge::operator[](uint index) const {
    throw "TODO: reconstruct 0x1ffeee0";
}
// XP2 pending 0x1ffef20
GameCore::IDType GameCore::AI::ArmyKnowledge::GetUnit(uint unitType, uint index) const {
    throw "TODO: reconstruct 0x1ffef20";
}
// XP2 pending 0x1ffef80
int GameCore::AI::ArmyKnowledge::At(uint index, const GameCore::PlotCoord & loc, uint range, uint numTurns) const {
    throw "TODO: reconstruct 0x1ffef80";
}
// XP2 pending 0x1fff030
int GameCore::AI::ArmyKnowledge::UnitsAt(uint index, const GameCore::PlotCoord & loc, uint range, GameCore::AI::ArmyKnowledge::UnitInfoList & info, uint numTurns) const {
    throw "TODO: reconstruct 0x1fff030";
}
// XP2 pending 0x1fff100
int GameCore::AI::ArmyKnowledge::UnitsIn(uint index, GameCore::IDType area, GameCore::IDType region, GameCore::AI::ArmyKnowledge::UnitInfoList & info) const {
    throw "TODO: reconstruct 0x1fff100";
}
// XP2 pending 0x1fff1a0
int GameCore::AI::ArmyKnowledge::Units(uint index, GameCore::AI::ArmyKnowledge::UnitInfoList & info) const {
    throw "TODO: reconstruct 0x1fff1a0";
}
// XP2 pending 0x1fff230
void GameCore::AI::ArmyKnowledge::Reset() {
    throw "TODO: reconstruct 0x1fff230";
}
// XP2 pending 0x20f3390
GameCore::AI::ArmyKnowledge::const_iterator GameCore::AI::ArmyKnowledge::begin() const {
    throw "TODO: reconstruct 0x20f3390";
}
// XP2 pending 0x20f33a0
GameCore::AI::ArmyKnowledge::const_iterator GameCore::AI::ArmyKnowledge::end() const {
    throw "TODO: reconstruct 0x20f33a0";
}
// XP2 pending 0x20bcfb0
uint GameCore::AI::ArmyKnowledge::size() const {
    throw "TODO: reconstruct 0x20bcfb0";
}
// XP2 pending 0x1ffd7c0
AutoVariableString GameCore::AI::ArmyKnowledge::toString() const {
    throw "TODO: reconstruct 0x1ffd7c0";
}
// XP2 pending 0x1fff270
void GameCore::AI::ArmyKnowledge::LogArmyKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const {
    throw "TODO: reconstruct 0x1fff270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BarbarianKnowledge
// XP2 pending 0x2008550
GameCore::AI::BarbarianKnowledge::BarbarianKnowledge(const GameCore::AI::BarbarianKnowledge &) {
    throw "TODO: reconstruct 0x2008550";
}
// XP2 pending 0x1fff470
GameCore::AI::BarbarianKnowledge::BarbarianKnowledge() {
    throw "TODO: reconstruct 0x1fff470";
}
// XP2 pending 0x1fff490
GameCore::AI::BarbarianKnowledge::BarbarianKnowledge(const GameCore::Map::Plot::Instance & plot) {
    throw "TODO: reconstruct 0x1fff490";
}
// XP2 pending 0x20043a0
GameCore::AI::BarbarianKnowledge::~BarbarianKnowledge() {
    throw "TODO: reconstruct 0x20043a0";
}
// XP2 pending 0x1fff4b0
void GameCore::AI::BarbarianKnowledge::IncrementTurn() {
    throw "TODO: reconstruct 0x1fff4b0";
}
// XP2 pending 0x1fff4c0
void GameCore::AI::BarbarianKnowledge::UpdateCamp(const GameCore::Map::Plot::Instance & plot) {
    throw "TODO: reconstruct 0x1fff4c0";
}
// XP2 pending 0x2167540
const GameCore::PlotCoord & GameCore::AI::BarbarianKnowledge::GetLocation() const {
    throw "TODO: reconstruct 0x2167540";
}
// XP2 pending 0x1ffd930
AutoVariableString GameCore::AI::BarbarianKnowledge::toString() const {
    throw "TODO: reconstruct 0x1ffd930";
}
// XP2 pending 0x1fff520
void GameCore::AI::BarbarianKnowledge::LogBarbarianKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const {
    throw "TODO: reconstruct 0x1fff520";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityKnowledge
// XP2 pending 0x20042e0
GameCore::AI::CityKnowledge::~CityKnowledge() {
    throw "TODO: reconstruct 0x20042e0";
}
// XP2 pending 0x20079d0
GameCore::AI::CityKnowledge::CityKnowledge(GameCore::AI::CityKnowledge &&) {
    throw "TODO: reconstruct 0x20079d0";
}
// XP2 pending 0x2008390
GameCore::AI::CityKnowledge & GameCore::AI::CityKnowledge::operator=(GameCore::AI::CityKnowledge &&) {
    throw "TODO: reconstruct 0x2008390";
}
// XP2 pending 0x216f8e0
GameCore::AI::CityKnowledge::CityKnowledge(const GameCore::AI::CityKnowledge &) {
    throw "TODO: reconstruct 0x216f8e0";
}
// XP2 pending 0x1ffdeb0
GameCore::AI::CityKnowledge::CityKnowledge() {
    throw "TODO: reconstruct 0x1ffdeb0";
}
// XP2 pending 0x1ffe090
GameCore::AI::CityKnowledge::CityKnowledge(const GameCore::Player::CityID & id) {
    throw "TODO: reconstruct 0x1ffe090";
}
// XP2 pending 0x1ffe270
void GameCore::AI::CityKnowledge::IncrementTurn() {
    throw "TODO: reconstruct 0x1ffe270";
}
// XP2 pending 0x1ffe3f0
void GameCore::AI::CityKnowledge::Update(const GameCore::District::Instance & district) {
    throw "TODO: reconstruct 0x1ffe3f0";
}
// XP2 pending 0x1ffe710
void GameCore::AI::CityKnowledge::Update(GameCore::BuildingTypes wonder, const GameCore::PlotCoord & location) {
    throw "TODO: reconstruct 0x1ffe710";
}
// XP2 pending 0x2003a00
GameCore::Player::CityID GameCore::AI::CityKnowledge::GetId() const {
    throw "TODO: reconstruct 0x2003a00";
}
// XP2 pending 0x2003a10
GameCore::PlayerTypes GameCore::AI::CityKnowledge::GetOwner() const {
    throw "TODO: reconstruct 0x2003a10";
}
// XP2 pending 0x2004110
bool GameCore::AI::CityKnowledge::OwnedBy(GameCore::PlayerTypes player) const {
    throw "TODO: reconstruct 0x2004110";
}
// XP2 pending 0x21d6670
bool GameCore::AI::CityKnowledge::IsOriginalCapitalCity() const {
    throw "TODO: reconstruct 0x21d6670";
}
// XP2 pending 0x21d6680
bool GameCore::AI::CityKnowledge::IsCapitalCity() const {
    throw "TODO: reconstruct 0x21d6680";
}
// XP2 pending 0x206f300
bool GameCore::AI::CityKnowledge::IsOccupied() const {
    throw "TODO: reconstruct 0x206f300";
}
// XP2 pending 0x20def20
int GameCore::AI::CityKnowledge::TimeSinceSeen() const {
    throw "TODO: reconstruct 0x20def20";
}
// XP2 pending 0x21d6690
int GameCore::AI::CityKnowledge::GetExpectedYield(GameCore::YieldTypes yieldType) const {
    throw "TODO: reconstruct 0x21d6690";
}
// XP2 pending 0x2004100
const GameCore::PlotCoord & GameCore::AI::CityKnowledge::GetLocation() const {
    throw "TODO: reconstruct 0x2004100";
}
// XP2 pending 0x21b6ec0
int GameCore::AI::CityKnowledge::GetPopulation() const {
    throw "TODO: reconstruct 0x21b6ec0";
}
// XP2 pending 0x20def30
GameCore::ReligionTypes GameCore::AI::CityKnowledge::GetReligion() const {
    throw "TODO: reconstruct 0x20def30";
}
// XP2 pending 0x1ffe870
int GameCore::AI::CityKnowledge::GetNumDistricts() const {
    throw "TODO: reconstruct 0x1ffe870";
}
// XP2 pending 0x1ffe8c0
int GameCore::AI::CityKnowledge::GetNumWonders() const {
    throw "TODO: reconstruct 0x1ffe8c0";
}
// XP2 pending 0x20b3e70
GameCore::FixedPoint GameCore::AI::CityKnowledge::GetLoyalty() const {
    throw "TODO: reconstruct 0x20b3e70";
}
// XP2 pending 0x20b3e40
GameCore::FixedPoint GameCore::AI::CityKnowledge::GetLoyaltyChange() const {
    throw "TODO: reconstruct 0x20b3e40";
}
// XP2 pending 0x20b3e60
GameCore::PlayerTypes GameCore::AI::CityKnowledge::GetNextHighestIdentity() const {
    throw "TODO: reconstruct 0x20b3e60";
}
// XP2 pending 0x21d66c0
const Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CityKnowledge::GetCityGreatWorks() const {
    throw "TODO: reconstruct 0x21d66c0";
}
// XP2 pending 0x21d66d0
const GameCore::AI::CityKnowledge::ResourceIndexList<int> & GameCore::AI::CityKnowledge::GetOwnedResources() const {
    throw "TODO: reconstruct 0x21d66d0";
}
// XP2 pending 0x2002e00
int GameCore::AI::CityKnowledge::GetNumDefensiveDistricts() const {
    throw "TODO: reconstruct 0x2002e00";
}
// XP2 pending 0x1ffe7c0
int GameCore::AI::CityKnowledge::GetNumDefenses() const {
    throw "TODO: reconstruct 0x1ffe7c0";
}
// XP2 pending 0x1ffe960
int GameCore::AI::CityKnowledge::GetDefense(bool fullValue) const {
    throw "TODO: reconstruct 0x1ffe960";
}
// XP2 pending 0x1ffd9d0
AutoVariableString GameCore::AI::CityKnowledge::toString() const {
    throw "TODO: reconstruct 0x1ffd9d0";
}
// XP2 pending 0x1ffeab0
void GameCore::AI::CityKnowledge::LogCityKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const {
    throw "TODO: reconstruct 0x1ffeab0";
}
// XP2 pending 0x1ffe280
void GameCore::AI::CityKnowledge::Update(const GameCore::City::Instance & city) {
    throw "TODO: reconstruct 0x1ffe280";
}
// XP2 pending 0x1ffc990
void GameCore::AI::CityKnowledge::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x1ffc990";
}
// XP2 pending 0x1ffc7e0
void GameCore::AI::CityKnowledge::Write(Serialization::OStream & stream) const {
    throw "TODO: reconstruct 0x1ffc7e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityTradeInfo
// XP2 pending 0x2003920
GameCore::AI::CityTradeInfo::~CityTradeInfo() {
    throw "TODO: reconstruct 0x2003920";
}
// XP2 pending 0x2003a70
GameCore::AI::CityTradeInfo & GameCore::AI::CityTradeInfo::operator=(GameCore::AI::CityTradeInfo &&) {
    throw "TODO: reconstruct 0x2003a70";
}
// XP2 pending 0x21b1330
GameCore::AI::CityTradeInfo & GameCore::AI::CityTradeInfo::operator=(const GameCore::AI::CityTradeInfo &) {
    throw "TODO: reconstruct 0x21b1330";
}
// XP2 pending 0x20038b0
GameCore::AI::CityTradeInfo::CityTradeInfo() {
    throw "TODO: reconstruct 0x20038b0";
}
// XP2 pending 0x1fffbe0
void GameCore::AI::CityTradeInfo::Clear() {
    throw "TODO: reconstruct 0x1fffbe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CivKnowledge
// XP2 pending 0x21b0ed0
GameCore::AI::CivKnowledge & GameCore::AI::CivKnowledge::operator=(const GameCore::AI::CivKnowledge &) {
    throw "TODO: reconstruct 0x21b0ed0";
}
// XP2 pending 0x2000370
GameCore::AI::CivKnowledge::CivKnowledge() {
    throw "TODO: reconstruct 0x2000370";
}
// XP2 pending 0x20004f0
GameCore::AI::CivKnowledge::~CivKnowledge() {
    throw "TODO: reconstruct 0x20004f0";
}
// XP2 pending 0x20006c0
void GameCore::AI::CivKnowledge::Initialize(GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x20006c0";
}
// XP2 pending 0x2000600
void GameCore::AI::CivKnowledge::Uninitialize() {
    throw "TODO: reconstruct 0x2000600";
}
// XP2 pending 0x2000840
void GameCore::AI::CivKnowledge::InitLogging() {
    throw "TODO: reconstruct 0x2000840";
}
// XP2 pending 0x1fe5710
uint GameCore::AI::CivKnowledge::NumKnownCities() const {
    throw "TODO: reconstruct 0x1fe5710";
}
// XP2 pending 0x2167550
const GameCore::AI::CityKnowledge & GameCore::AI::CivKnowledge::GetKnownCity(uint i) const {
    throw "TODO: reconstruct 0x2167550";
}
// XP2 pending 0x20008a0
const GameCore::AI::CityKnowledge * GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID id) const {
    throw "TODO: reconstruct 0x20008a0";
}
// XP2 pending 0x20039c0
const GameCore::AI::CivKnowledge::CityKnowledgeList & GameCore::AI::CivKnowledge::GetKnownCities() const {
    throw "TODO: reconstruct 0x20039c0";
}
// XP2 pending 0x2000920
void GameCore::AI::CivKnowledge::IncrementTurn() {
    throw "TODO: reconstruct 0x2000920";
}
// XP2 pending 0x2000fb0
void GameCore::AI::CivKnowledge::DestroyCity(const GameCore::Player::ComponentID & id) {
    throw "TODO: reconstruct 0x2000fb0";
}
// XP2 pending 0x2001030
void GameCore::AI::CivKnowledge::UpdateCity(const GameCore::Player::ComponentID & id) {
    throw "TODO: reconstruct 0x2001030";
}
// XP2 pending 0x2001130
void GameCore::AI::CivKnowledge::UpdateWonder(GameCore::BuildingTypes wonder, const GameCore::PlotCoord & location) {
    throw "TODO: reconstruct 0x2001130";
}
// XP2 pending 0x2001230
void GameCore::AI::CivKnowledge::UpdateUnit(GameCore::PlayerTypes owner, GameCore::UnitTypes unit, const GameCore::PlotCoord & location, uint damage, GameCore::MilitaryFormationTypes formation, GameCore::IDType unitId) {
    throw "TODO: reconstruct 0x2001230";
}
// XP2 pending 0x20012b0
void GameCore::AI::CivKnowledge::UpdateBarbarianCamp(const GameCore::Map::Plot::Instance & plot) {
    throw "TODO: reconstruct 0x20012b0";
}
// XP2 pending 0x2001370
void GameCore::AI::CivKnowledge::IntroducePlayer(GameCore::PlayerTypes player) {
    throw "TODO: reconstruct 0x2001370";
}
// XP2 pending 0x20013a0
void GameCore::AI::CivKnowledge::RemovePlayer(GameCore::PlayerTypes player) {
    throw "TODO: reconstruct 0x20013a0";
}
// XP2 pending 0x1fe5730
GameCore::FixedPoint GameCore::AI::CivKnowledge::GetAverageYield(GameCore::YieldTypes yield) const {
    throw "TODO: reconstruct 0x1fe5730";
}
// XP2 pending 0x1fe5760
GameCore::FixedPoint GameCore::AI::CivKnowledge::GetYieldError(GameCore::YieldTypes yield) const {
    throw "TODO: reconstruct 0x1fe5760";
}
// XP2 pending 0x2001490
bool GameCore::AI::CivKnowledge::IsAnyoneBuilding(GameCore::BuildingTypes building, bool onlyConsiderOthers) const {
    throw "TODO: reconstruct 0x2001490";
}
// XP2 pending 0x2001520
int GameCore::AI::CivKnowledge::GetNumKnownUnits(GameCore::PlayerTypes player, GameCore::UnitTypes unit) const {
    throw "TODO: reconstruct 0x2001520";
}
// XP2 pending 0x2001540
int GameCore::AI::CivKnowledge::GetArmyAt(GameCore::PlayerTypes player, const GameCore::PlotCoord & location, uint range, GameCore::AI::CivKnowledge::ArmyInfo & info, int referenceStrength, uint turnsSinceSeen, bool includeCityAttacks) const {
    throw "TODO: reconstruct 0x2001540";
}
// XP2 pending 0x2001890
bool GameCore::AI::CivKnowledge::GetFullArmyAt(GameCore::PlayerTypes player, const GameCore::PlotCoord & location, uint range, GameCore::AI::CivKnowledge::ArmyInfo & info, uint turnsSinceSeen) const {
    throw "TODO: reconstruct 0x2001890";
}
// XP2 pending 0x20019e0
bool GameCore::AI::CivKnowledge::GetFullArmyIn(GameCore::PlayerTypes player, const GameCore::Map::Area::Instance * area, const GameCore::Map::Region::Instance * region, GameCore::AI::CivKnowledge::ArmyInfo & info, uint turnsSinceSeen) const {
    throw "TODO: reconstruct 0x20019e0";
}
// XP2 pending 0x2001b60
int GameCore::AI::CivKnowledge::GetArmyStrength(GameCore::PlayerTypes player, const GameCore::Map::Area::Instance * area, const GameCore::Map::Region::Instance * region, uint turnsSinceSeen) const {
    throw "TODO: reconstruct 0x2001b60";
}
// XP2 pending 0x2001d20
void GameCore::AI::CivKnowledge::GetUnseenUnits(GameCore::PlayerTypes playerId, GameCore::AI::CivKnowledge::ArmyInfo & info, int turnsSinceSeen, int allowedRange) const {
    throw "TODO: reconstruct 0x2001d20";
}
// XP2 pending 0x2004220
const GameCore::AI::ArmyKnowledge & GameCore::AI::CivKnowledge::GetArmyKnowledge(GameCore::PlayerTypes player) const {
    throw "TODO: reconstruct 0x2004220";
}
// XP2 pending 0x20bd100
int GameCore::AI::CivKnowledge::GetTotalHostileArmiesOfType(GameCore::UnitTypes eUnitType) const {
    throw "TODO: reconstruct 0x20bd100";
}
// XP2 pending 0x2001ed0
void GameCore::AI::CivKnowledge::StartWar(GameCore::PlayerTypes opponent, GameCore::WarTypes warType, GameCore::FixedPoint goalScore) {
    throw "TODO: reconstruct 0x2001ed0";
}
// XP2 pending 0x2001f20
void GameCore::AI::CivKnowledge::UnitKilledBy(const GameCore::Unit::Instance * unit, GameCore::PlayerTypes player) {
    throw "TODO: reconstruct 0x2001f20";
}
// XP2 pending 0x206dfa0
const GameCore::AI::WarKnowledge & GameCore::AI::CivKnowledge::GetWarKnowledge(GameCore::PlayerTypes opponent) const {
    throw "TODO: reconstruct 0x206dfa0";
}
// XP2 pending 0x21aca50
GameCore::AI::WarKnowledge & GameCore::AI::CivKnowledge::EditWarKnowledge(GameCore::PlayerTypes opponent) {
    throw "TODO: reconstruct 0x21aca50";
}
// XP2 pending 0x2001fb0
void GameCore::AI::CivKnowledge::InitializePlayer(GameCore::PlayerTypes player) {
    throw "TODO: reconstruct 0x2001fb0";
}
// XP2 pending 0x2002030
const GameCore::AI::PlayerKnowledge & GameCore::AI::CivKnowledge::GetPlayerKnowledge(GameCore::PlayerTypes player) const {
    throw "TODO: reconstruct 0x2002030";
}
// XP2 pending 0x1fcd160
uint GameCore::AI::CivKnowledge::NumKnownCamps() const {
    throw "TODO: reconstruct 0x1fcd160";
}
// XP2 pending 0x2167530
const GameCore::AI::CivKnowledge::BarbarianKnowledgeList & GameCore::AI::CivKnowledge::GetKnownBarbCamps() const {
    throw "TODO: reconstruct 0x2167530";
}
// XP2 pending 0x21d6870
const GameCore::AI::TradeKnowledge & GameCore::AI::CivKnowledge::GetTradeKnowledge() const {
    throw "TODO: reconstruct 0x21d6870";
}
// XP2 pending 0x1ffdbe0
AutoVariableString GameCore::AI::CivKnowledge::toString() const {
    throw "TODO: reconstruct 0x1ffdbe0";
}
// XP2 pending 0x2002070
void GameCore::AI::CivKnowledge::LogCivKnowledge() const {
    throw "TODO: reconstruct 0x2002070";
}
// XP2 pending 0x1ffd430
void GameCore::AI::CivKnowledge::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x1ffd430";
}
// XP2 pending 0x1ffd320
void GameCore::AI::CivKnowledge::Write(Serialization::OStream & stream) const {
    throw "TODO: reconstruct 0x1ffd320";
}
// XP2 pending 0x2000e90
void GameCore::AI::CivKnowledge::GenerateCalculatedValues() {
    throw "TODO: reconstruct 0x2000e90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CivKnowledge::ArmyUnitInfo
// XP2 pending 0x20086c0
GameCore::AI::CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::AI::CivKnowledge::ArmyUnitInfo &&) {
    throw "TODO: reconstruct 0x20086c0";
}
// XP2 pending 0x216fc90
GameCore::AI::CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(const GameCore::AI::CivKnowledge::ArmyUnitInfo &) {
    throw "TODO: reconstruct 0x216fc90";
}
// XP2 pending 0x2004570
GameCore::AI::CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes unit, uint num) {
    throw "TODO: reconstruct 0x2004570";
}
// XP2 pending 0x20045e0
GameCore::AI::CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes unit, const GameCore::PlotCoord & location) {
    throw "TODO: reconstruct 0x20045e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DistrictDefenses
// XP2 pending 0x2006820
GameCore::AI::DistrictDefenses::DistrictDefenses() {
    throw "TODO: reconstruct 0x2006820";
}
// XP2 pending 0x20068e0
GameCore::AI::DistrictDefenses::DistrictDefenses(GameCore::AI::DistrictDefenses &&) {
    throw "TODO: reconstruct 0x20068e0";
}
// XP2 pending 0x216fb20
GameCore::AI::DistrictDefenses::DistrictDefenses(const GameCore::AI::DistrictDefenses &) {
    throw "TODO: reconstruct 0x216fb20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerKnowledge
// XP2 pending 0x20081e0
GameCore::AI::PlayerKnowledge::PlayerKnowledge(GameCore::AI::PlayerKnowledge &&) {
    throw "TODO: reconstruct 0x20081e0";
}
// XP2 pending 0x2008c40
GameCore::AI::PlayerKnowledge::PlayerKnowledge(const GameCore::AI::PlayerKnowledge &) {
    throw "TODO: reconstruct 0x2008c40";
}
// XP2 pending 0x1fffab0
GameCore::AI::PlayerKnowledge::PlayerKnowledge() {
    throw "TODO: reconstruct 0x1fffab0";
}
// XP2 pending 0x2003e10
void GameCore::AI::PlayerKnowledge::Initialize(GameCore::PlayerTypes player) {
    throw "TODO: reconstruct 0x2003e10";
}
// XP2 pending 0x1fffad0
void GameCore::AI::PlayerKnowledge::Update() {
    throw "TODO: reconstruct 0x1fffad0";
}
// XP2 pending 0x20046c0
GameCore::FixedPoint GameCore::AI::PlayerKnowledge::VictoryProgress() const {
    throw "TODO: reconstruct 0x20046c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TradeKnowledge
// XP2 pending 0x21b1070
GameCore::AI::TradeKnowledge & GameCore::AI::TradeKnowledge::operator=(const GameCore::AI::TradeKnowledge &) {
    throw "TODO: reconstruct 0x21b1070";
}
// XP2 pending 0x1fffc90
GameCore::AI::TradeKnowledge::TradeKnowledge() {
    throw "TODO: reconstruct 0x1fffc90";
}
// XP2 pending 0x1fffcb0
GameCore::AI::TradeKnowledge::~TradeKnowledge() {
    throw "TODO: reconstruct 0x1fffcb0";
}
// XP2 pending 0x1fffcc0
void GameCore::AI::TradeKnowledge::Initialize(GameCore::PlayerTypes player) {
    throw "TODO: reconstruct 0x1fffcc0";
}
// XP2 pending 0x1fffcd0
void GameCore::AI::TradeKnowledge::Uninitialize() {
    throw "TODO: reconstruct 0x1fffcd0";
}
// XP2 pending 0x1fffce0
void GameCore::AI::TradeKnowledge::IncrementTurn() {
    throw "TODO: reconstruct 0x1fffce0";
}
// XP2 pending 0x2000340
void GameCore::AI::TradeKnowledge::DoTurnActivate() {
    throw "TODO: reconstruct 0x2000340";
}
// XP2 pending 0x2000350
void GameCore::AI::TradeKnowledge::Reset() {
    throw "TODO: reconstruct 0x2000350";
}
// XP2 pending 0x2004750
const GameCore::AI::CityTradeInfo & GameCore::AI::TradeKnowledge::GetBestTradeCity() const {
    throw "TODO: reconstruct 0x2004750";
}
// XP2 pending 0x2000360
AutoVariableString GameCore::AI::TradeKnowledge::toString() const {
    throw "TODO: reconstruct 0x2000360";
}
// XP2 pending 0x1fffcf0
void GameCore::AI::TradeKnowledge::CalculateBestTradeRouteValue() {
    throw "TODO: reconstruct 0x1fffcf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitInfo
// XP2 pending 0x20045b0
GameCore::AI::UnitInfo::UnitInfo(const GameCore::AI::UnitInfo &) {
    throw "TODO: reconstruct 0x20045b0";
}
// XP2 pending 0x2005c20
GameCore::AI::UnitInfo::UnitInfo(GameCore::AI::UnitInfo &&) {
    throw "TODO: reconstruct 0x2005c20";
}
// XP2 pending 0x2007160
GameCore::AI::UnitInfo::UnitInfo() {
    throw "TODO: reconstruct 0x2007160";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::WarKnowledge
// XP2 pending 0x2008350
GameCore::AI::WarKnowledge::WarKnowledge(GameCore::AI::WarKnowledge &&) {
    throw "TODO: reconstruct 0x2008350";
}
// XP2 pending 0x2008fc0
GameCore::AI::WarKnowledge::WarKnowledge(const GameCore::AI::WarKnowledge &) {
    throw "TODO: reconstruct 0x2008fc0";
}
// XP2 pending 0x1fff550
GameCore::AI::WarKnowledge::WarKnowledge() {
    throw "TODO: reconstruct 0x1fff550";
}
// XP2 pending 0x1fff580
void GameCore::AI::WarKnowledge::Initialize(GameCore::PlayerTypes opponent, GameCore::WarTypes warType, GameCore::FixedPoint goalScore) {
    throw "TODO: reconstruct 0x1fff580";
}
// XP2 pending 0x1fff5b0
void GameCore::AI::WarKnowledge::DecayScore() {
    throw "TODO: reconstruct 0x1fff5b0";
}
// XP2 pending 0x1fff690
void GameCore::AI::WarKnowledge::CaptureUnit(GameCore::UnitTypes capturedUnit, GameCore::FixedPoint unitValue) {
    throw "TODO: reconstruct 0x1fff690";
}
// XP2 pending 0x1fff6a0
void GameCore::AI::WarKnowledge::CaptureCity(GameCore::Player::CityID city) {
    throw "TODO: reconstruct 0x1fff6a0";
}
// XP2 pending 0x1fff6b0
void GameCore::AI::WarKnowledge::EnemyKilledMyUnit(const GameCore::Unit::Instance * unit) {
    throw "TODO: reconstruct 0x1fff6b0";
}
// XP2 pending 0x1fff720
void GameCore::AI::WarKnowledge::KilledEnemyUnit(const GameCore::Unit::Instance * unit) {
    throw "TODO: reconstruct 0x1fff720";
}
// XP2 pending 0x1fff790
void GameCore::AI::WarKnowledge::ImprovementPillaged(GameCore::ImprovementTypes improvement, bool mine) {
    throw "TODO: reconstruct 0x1fff790";
}
// XP2 pending 0x1fff7d0
void GameCore::AI::WarKnowledge::BuildingPillaged(GameCore::BuildingTypes building, bool mine) {
    throw "TODO: reconstruct 0x1fff7d0";
}
// XP2 pending 0x1fff840
void GameCore::AI::WarKnowledge::DistrictPillaged(GameCore::DistrictTypes district, bool mine) {
    throw "TODO: reconstruct 0x1fff840";
}
// XP2 pending 0x1fff8b0
void GameCore::AI::WarKnowledge::CityAttacked(GameCore::Player::CityID city, const GameCore::AI::CityKnowledge & knowledge, bool mine) {
    throw "TODO: reconstruct 0x1fff8b0";
}
// XP2 pending 0x1fff950
void GameCore::AI::WarKnowledge::LoseCity(GameCore::Player::CityID city, const GameCore::AI::CityKnowledge & knowledge, bool isMyCity) {
    throw "TODO: reconstruct 0x1fff950";
}
// XP2 pending 0x2003ff0
GameCore::PlayerTypes GameCore::AI::WarKnowledge::Opponent() const {
    throw "TODO: reconstruct 0x2003ff0";
}
// XP2 pending 0x2004700
GameCore::FixedPoint GameCore::AI::WarKnowledge::CurrentWarScore() const {
    throw "TODO: reconstruct 0x2004700";
}
// XP2 pending 0x2004720
GameCore::FixedPoint GameCore::AI::WarKnowledge::Goal() const {
    throw "TODO: reconstruct 0x2004720";
}
// XP2 pending 0x1ffde30
AutoVariableString GameCore::AI::WarKnowledge::toString() const {
    throw "TODO: reconstruct 0x1ffde30";
}
// XP2 pending 0x1fff9f0
void GameCore::AI::WarKnowledge::LogWarKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const {
    throw "TODO: reconstruct 0x1fff9f0";
}
#endif // XP2 scaffold
