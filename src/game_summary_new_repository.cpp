
#if 0 // XP2 scaffold
// GameCore::GameSummary::DataPoint
// XP2 pending 0x2a29eb0
GameCore::GameSummary::DataPoint::DataPoint(const GameCore::GameSummary::DataPoint &) {
    throw "TODO: reconstruct 0x2a29eb0";
}
// XP2 pending 0x2d37320
GameCore::GameSummary::DataPoint::DataPoint() {
    throw "TODO: reconstruct 0x2d37320";
}
// XP2 pending 0x2d38830
GameCore::GameSummary::DataPoint & GameCore::GameSummary::DataPoint::operator=(GameCore::GameSummary::DataPoint &&) {
    throw "TODO: reconstruct 0x2d38830";
}
// XP2 pending 0x2d355f0
int GameCore::GameSummary::DataPoint::AdjustValue(int v) {
    throw "TODO: reconstruct 0x2d355f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::DataSet
// XP2 pending 0x2a266a0
GameCore::GameSummary::DataSet::~DataSet() {
    throw "TODO: reconstruct 0x2a266a0";
}
// XP2 pending 0x2a2ad80
GameCore::GameSummary::DataSet::DataSet(const GameCore::GameSummary::DataSet &) {
    throw "TODO: reconstruct 0x2a2ad80";
}
// XP2 pending 0x2d373d0
GameCore::GameSummary::DataSet::DataSet() {
    throw "TODO: reconstruct 0x2d373d0";
}
// XP2 pending 0x2d38c40
GameCore::GameSummary::DataSet & GameCore::GameSummary::DataSet::operator=(GameCore::GameSummary::DataSet &&) {
    throw "TODO: reconstruct 0x2d38c40";
}
// XP2 pending 0x2d35650
bool GameCore::GameSummary::DataSet::GetValue(int x, int & y) const {
    throw "TODO: reconstruct 0x2d35650";
}
// XP2 pending 0x2d354d0
void GameCore::GameSummary::DataSet::SetValue(int x, int y) {
    throw "TODO: reconstruct 0x2d354d0";
}
// XP2 pending 0x2d356f0
int GameCore::GameSummary::DataSet::AdjustValue(int x, int y_delta) {
    throw "TODO: reconstruct 0x2d356f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::InternedString
// XP2 pending 0x2d35560
GameCore::GameSummary::InternedString::InternedString() {
    throw "TODO: reconstruct 0x2d35560";
}
// XP2 pending 0x2d35570
GameCore::GameSummary::InternedString::InternedString(const char * szString) {
    throw "TODO: reconstruct 0x2d35570";
}
// XP2 pending 0x2d35590
const char * GameCore::GameSummary::InternedString::c_str() const {
    throw "TODO: reconstruct 0x2d35590";
}
// XP2 pending 0x2d355a0
bool GameCore::GameSummary::InternedString::empty() const {
    throw "TODO: reconstruct 0x2d355a0";
}
// XP2 pending 0x2d355b0
bool GameCore::GameSummary::InternedString::matches(const char * szOther) const {
    throw "TODO: reconstruct 0x2d355b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::Object
// XP2 pending 0x2a280d0
GameCore::GameSummary::Object::Object(const GameCore::GameSummary::Object &) {
    throw "TODO: reconstruct 0x2a280d0";
}
// XP2 pending 0x2d37280
GameCore::GameSummary::Object::Object() {
    throw "TODO: reconstruct 0x2d37280";
}
// XP2 pending 0x2d384c0
GameCore::GameSummary::Object::Object(GameCore::GameSummary::Object &&) {
    throw "TODO: reconstruct 0x2d384c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::Repository
// XP2 pending 0x2d357a0
GameCore::GameSummary::Repository::Repository() {
    throw "TODO: reconstruct 0x2d357a0";
}
// XP2 pending 0x2a2bfe0
GameCore::GameSummary::Repository::~Repository() {
    throw "TODO: reconstruct 0x2a2bfe0";
}
// XP2 pending 0x2a2c040
GameCore::GameSummary::Repository::~Repository() {
    throw "TODO: reconstruct 0x2a2c040";
}
// XP2 pending 0x2d35810
const std::__1::deque<GameCore::GameSummary::RulesetType, std::__1::allocator<GameCore::GameSummary::RulesetType> > & GameCore::GameSummary::Repository::GetRulesetTypes() const {
    throw "TODO: reconstruct 0x2d35810";
}
// XP2 pending 0x2d35820
void GameCore::GameSummary::Repository::AddRulesetType(const char * szType, const char * szKind, const char * szName, const char * szIcon) {
    throw "TODO: reconstruct 0x2d35820";
}
// XP2 pending 0x2d359d0
const std::__1::deque<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> > & GameCore::GameSummary::Repository::GetObjects() const {
    throw "TODO: reconstruct 0x2d359d0";
}
// XP2 pending 0x2d359e0
int GameCore::GameSummary::Repository::CreateObject(const char * szType, GameCore::PlayerTypes eOwnerPlayer, const char * szName, GameCore::Player::ComponentID componentId, int plotIndex, const char * szExtraData, const char * szIcon) {
    throw "TODO: reconstruct 0x2d359e0";
}
// XP2 pending 0x2d35a90
int GameCore::GameSummary::Repository::FindObjectId(const char * szType, GameCore::PlayerTypes eOwnerPlayer, const char * szName, GameCore::Player::ComponentID componentId, int plotIndex, const char * szExtraData) {
    throw "TODO: reconstruct 0x2d35a90";
}
// XP2 pending 0x2d35b60
int GameCore::GameSummary::Repository::FindFirstObjectId(const char * szType, GameCore::PlayerTypes eOwnerPlayer, GameCore::Player::ComponentID componentId, int plotIndex, const char * szExtraData) {
    throw "TODO: reconstruct 0x2d35b60";
}
// XP2 pending 0x2d35c30
int GameCore::GameSummary::Repository::FindFirstObjectId(const char * szType, GameCore::PlayerTypes eOwnerPlayer, GameCore::Player::ComponentID componentId, const char * szExtraData) {
    throw "TODO: reconstruct 0x2d35c30";
}
// XP2 pending 0x2d35cf0
GameCore::GameSummary::Object * GameCore::GameSummary::Repository::FindObject(int objectId) {
    throw "TODO: reconstruct 0x2d35cf0";
}
// XP2 pending 0x2d35d90
const std::__1::deque<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > > & GameCore::GameSummary::Repository::GetDataPoints() const {
    throw "TODO: reconstruct 0x2d35d90";
}
// XP2 pending 0x2d35da0
GameCore::GameSummary::DataPoint * GameCore::GameSummary::Repository::GetDataPoint(int lookupId) {
    throw "TODO: reconstruct 0x2d35da0";
}
// XP2 pending 0x2d35e10
GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> > GameCore::GameSummary::Repository::FindDataPoint(const char * szDataPoint, int objectId) {
    throw "TODO: reconstruct 0x2d35e10";
}
// XP2 pending 0x2d35f50
GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> > GameCore::GameSummary::Repository::FindDataPoint(const char * szDataPoint, int objectId, const char * szType) {
    throw "TODO: reconstruct 0x2d35f50";
}
// XP2 pending 0x2d360e0
std::__1::pair<int, GameCore::GameSummary::DataPoint *> GameCore::GameSummary::Repository::GetOrCreateDataPoint(const char * szDataPoint, int objectId) {
    throw "TODO: reconstruct 0x2d360e0";
}
// XP2 pending 0x2d361d0
std::__1::pair<int, GameCore::GameSummary::DataPoint *> GameCore::GameSummary::Repository::GetOrCreateDataPoint(const char * szDataPoint, int objectId, const char * szType) {
    throw "TODO: reconstruct 0x2d361d0";
}
// XP2 pending 0x2d362e0
void GameCore::GameSummary::Repository::SetDataPoint(const char * szDataPoint, int objectId, const char * szType, int value) {
    throw "TODO: reconstruct 0x2d362e0";
}
// XP2 pending 0x2d36300
void GameCore::GameSummary::Repository::SetDataPoint(const char * szDataPoint, int objectId, int value) {
    throw "TODO: reconstruct 0x2d36300";
}
// XP2 pending 0x2d36320
void GameCore::GameSummary::Repository::SetDataPoint(const char * szDataPoint, const char * szType, int value) {
    throw "TODO: reconstruct 0x2d36320";
}
// XP2 pending 0x2d36350
void GameCore::GameSummary::Repository::SetDataPoint(const char * szDataPoint, int value) {
    throw "TODO: reconstruct 0x2d36350";
}
// XP2 pending 0x2d36370
void GameCore::GameSummary::Repository::SetDataPoint(const char * szDataPoint, int objectId, const char * szType, const char * szValue) {
    throw "TODO: reconstruct 0x2d36370";
}
// XP2 pending 0x2d363a0
void GameCore::GameSummary::Repository::SetDataPoint(const char * szDataPoint, int objectId, const char * szValue) {
    throw "TODO: reconstruct 0x2d363a0";
}
// XP2 pending 0x2d363d0
void GameCore::GameSummary::Repository::SetDataPoint(const char * szDataPoint, const char * szType, const char * szValue) {
    throw "TODO: reconstruct 0x2d363d0";
}
// XP2 pending 0x2d36400
void GameCore::GameSummary::Repository::SetDataPoint(const char * szDataPoint, const char * szValue) {
    throw "TODO: reconstruct 0x2d36400";
}
// XP2 pending 0x2d36430
const std::__1::deque<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > > & GameCore::GameSummary::Repository::GetDataSets() const {
    throw "TODO: reconstruct 0x2d36430";
}
// XP2 pending 0x2d36440
GameCore::GameSummary::DataSet * GameCore::GameSummary::Repository::GetDataSet(int lookupId) {
    throw "TODO: reconstruct 0x2d36440";
}
// XP2 pending 0x2d364b0
GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet *> > GameCore::GameSummary::Repository::FindDataSet(const char * szDataSet, int objectId, const char * szType) {
    throw "TODO: reconstruct 0x2d364b0";
}
// XP2 pending 0x2d36600
std::__1::pair<int, GameCore::GameSummary::DataSet *> GameCore::GameSummary::Repository::GetOrCreateDataSet(const char * szDataSet, int objectId, const char * szType) {
    throw "TODO: reconstruct 0x2d36600";
}
// XP2 pending 0x2d36740
bool GameCore::GameSummary::Repository::GetDataSetValue(int lookupId, int x, int & y) {
    throw "TODO: reconstruct 0x2d36740";
}
// XP2 pending 0x2d36770
bool GameCore::GameSummary::Repository::SetDataSetValue(int lookupId, int x, int y) {
    throw "TODO: reconstruct 0x2d36770";
}
// XP2 pending 0x2d367a0
bool GameCore::GameSummary::Repository::AdjustDataSetValue(int lookupId, int x, int y_delta) {
    throw "TODO: reconstruct 0x2d367a0";
}
// XP2 pending 0x2d367d0
bool GameCore::GameSummary::Repository::AdjustDataSetValue(int lookupId, int x, int y_delta, int & y) {
    throw "TODO: reconstruct 0x2d367d0";
}
// XP2 pending 0x2d36800
bool GameCore::GameSummary::Repository::SetDataSetValue(const char * szDataSet, int objectId, int x, int y) {
    throw "TODO: reconstruct 0x2d36800";
}
// XP2 pending 0x2d36830
bool GameCore::GameSummary::Repository::AdjustDataSetValue(const char * szDataSet, int objectId, int x, int y_delta) {
    throw "TODO: reconstruct 0x2d36830";
}
// XP2 pending 0x2d36860
bool GameCore::GameSummary::Repository::AdjustDataSetValue(const char * szDataSet, int objectId, int x, int y_delta, int & y) {
    throw "TODO: reconstruct 0x2d36860";
}
// XP2 pending 0x2d36890
bool GameCore::GameSummary::Repository::SetDataSetValue(const char * szDataSet, int objectId, const char * szType, int x, int y) {
    throw "TODO: reconstruct 0x2d36890";
}
// XP2 pending 0x2d368c0
bool GameCore::GameSummary::Repository::AdjustDataSetValue(const char * szDataSet, int objectId, const char * szType, int x, int y_delta) {
    throw "TODO: reconstruct 0x2d368c0";
}
// XP2 pending 0x2d368f0
bool GameCore::GameSummary::Repository::AdjustDataSetValue(const char * szDataSet, int objectId, const char * szType, int x, int y_delta, int & y) {
    throw "TODO: reconstruct 0x2d368f0";
}
// XP2 pending 0x2d36920
bool GameCore::GameSummary::Repository::SetDataSetValue(const char * szDataSet, const char * szType, int x, int y) {
    throw "TODO: reconstruct 0x2d36920";
}
// XP2 pending 0x2d36950
bool GameCore::GameSummary::Repository::AdjustDataSetValue(const char * szDataSet, const char * szType, int x, int y_delta) {
    throw "TODO: reconstruct 0x2d36950";
}
// XP2 pending 0x2d36980
bool GameCore::GameSummary::Repository::AdjustDataSetValue(const char * szDataSet, const char * szType, int x, int y_delta, int & y) {
    throw "TODO: reconstruct 0x2d36980";
}
// XP2 pending 0x2d35970
GameCore::GameSummary::InternedString GameCore::GameSummary::Repository::PoolString(const char * szString) {
    throw "TODO: reconstruct 0x2d35970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::RulesetType
// XP2 pending 0x2d371f0
GameCore::GameSummary::RulesetType::RulesetType() {
    throw "TODO: reconstruct 0x2d371f0";
}
#endif // XP2 scaffold
