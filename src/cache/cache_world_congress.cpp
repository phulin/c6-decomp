
#if 0 // XP2 scaffold
// GameCore::Cache::Congress::Manager
// XP2 pending 0x280b650
const GameCore::Cache::Congress::Manager & GameCore::Cache::Congress::Manager::Get() {
    throw "TODO: reconstruct 0x280b650";
}
// XP2 pending 0x280b670
GameCore::Cache::Congress::Manager & GameCore::Cache::Congress::Manager::Edit() {
    throw "TODO: reconstruct 0x280b670";
}
// XP2 pending 0x280b690
void GameCore::Cache::Congress::Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    throw "TODO: reconstruct 0x280b690";
}
// XP2 pending 0x280b710
GameCore::Cache::Congress::Manager * GameCore::Cache::Congress::Manager::CreateComponent() {
    throw "TODO: reconstruct 0x280b710";
}
// XP2 pending 0x280b780
GameCore::Cache::Congress::Manager::Manager() {
    throw "TODO: reconstruct 0x280b780";
}
// XP2 pending 0x280b7c0
GameCore::Cache::Congress::Manager::~Manager() {
    throw "TODO: reconstruct 0x280b7c0";
}
// XP2 pending 0x280b7f0
GameCore::Cache::Congress::Manager::~Manager() {
    throw "TODO: reconstruct 0x280b7f0";
}
// XP2 pending 0x280b810
void GameCore::Cache::Congress::Manager::Initialize(GameCore::Game::IInstance * pkParent) {
    throw "TODO: reconstruct 0x280b810";
}
// XP2 pending 0x280b820
void GameCore::Cache::Congress::Manager::Uninitialize() {
    throw "TODO: reconstruct 0x280b820";
}
// XP2 pending 0x280b830
void GameCore::Cache::Congress::Manager::Reset() {
    throw "TODO: reconstruct 0x280b830";
}
// XP2 pending 0x280b840
void GameCore::Cache::Congress::Manager::InitializeCache(bool bInitailizeChildObjects) {
    throw "TODO: reconstruct 0x280b840";
}
// XP2 pending 0x280b860
void GameCore::Cache::Congress::Manager::UpdateCache(bool bUpdateChildObjects, bool bSyncCheck) {
    throw "TODO: reconstruct 0x280b860";
}
// XP2 pending 0x280b890
const GameCore::Cache::Congress::Manager::Values & GameCore::Cache::Congress::Manager::GetCacheValues() const {
    throw "TODO: reconstruct 0x280b890";
}
// XP2 pending 0x280b850
void GameCore::Cache::Congress::Manager::Fill(GameCore::Cache::Congress::Manager::Values & kValues, bool bUpdateChildObjects) {
    throw "TODO: reconstruct 0x280b850";
}
// XP2 pending 0x280b870
void GameCore::Cache::Congress::Manager::Check(const GameCore::Cache::Congress::Manager::Values & kValues) {
    throw "TODO: reconstruct 0x280b870";
}
// XP2 pending 0x280c290
bool GameCore::Cache::Congress::Manager::AreResolutionsNew() const {
    throw "TODO: reconstruct 0x280c290";
}
// XP2 pending 0x280b8a0
GameCore::TurnSegmentTypes GameCore::Cache::Congress::Manager::GetResolutions(Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1, 0> > & outputGuys, GameCore::PlayerTypes whichPlayer) const {
    throw "TODO: reconstruct 0x280b8a0";
}
// XP2 pending 0x280be10
GameCore::TurnSegmentTypes GameCore::Cache::Congress::Manager::GetDiscussions(Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1, 0> > & outputGuys, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> > & outputSenders, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> > & outputTargets, GameCore::PlayerTypes whichPlayer, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & iExtraInfo, bool bWantToPropose) const {
    throw "TODO: reconstruct 0x280be10";
}
// XP2 pending 0x280ba50
Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > GameCore::Cache::Congress::Manager::GetPossibleResolutionTargets(GameCore::PlayerTypes ePlayer, GameCore::ResolutionTypes eRes) const {
    throw "TODO: reconstruct 0x280ba50";
}
// XP2 pending 0x280baa0
Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > GameCore::Cache::Congress::Manager::GetPossibleResolutionTargetsForUI(GameCore::PlayerTypes ePlayer, GameCore::ResolutionTypes eRes) const {
    throw "TODO: reconstruct 0x280baa0";
}
// XP2 pending 0x280baf0
Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > GameCore::Cache::Congress::Manager::GetResolutionSummary(GameCore::ResolutionTypes inputType, bool bOld) const {
    throw "TODO: reconstruct 0x280baf0";
}
// XP2 pending 0x280cba0
void GameCore::Cache::Congress::Manager::GetResolutionFavored(GameCore::ResolutionTypes eRes, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> > & vFavoredPlayers, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> > & vDisfavoredPlayers) const {
    throw "TODO: reconstruct 0x280cba0";
}
// XP2 pending 0x280c2c0
void GameCore::Cache::Congress::Manager::GetReviewItems(Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1, 0> > & vOutputDiscussions, Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1, 0> > & vDiscussionData, Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1, 0> > & vOutputResolutions, Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1, 0> > & vResolutionsData) const {
    throw "TODO: reconstruct 0x280c2c0";
}
// XP2 pending 0x280c800
GameCore::Cache::Congress::Manager::ReviewItemReturn GameCore::Cache::Congress::Manager::GetSingleReviewItem(GameCore::ResolutionTypes eRes) const {
    throw "TODO: reconstruct 0x280c800";
}
// XP2 pending 0x280bdc0
const char * GameCore::Cache::Congress::Manager::GetResolutionTypeString(GameCore::ResolutionTypes eRes) const {
    throw "TODO: reconstruct 0x280bdc0";
}
// XP2 pending 0x280bde0
GameCore::PlayerTypes GameCore::Cache::Congress::Manager::GetResolutionWinningPlayer(GameCore::ResolutionTypes inputType) const {
    throw "TODO: reconstruct 0x280bde0";
}
// XP2 pending 0x280b9b0
int GameCore::Cache::Congress::Manager::GetMaxVotesandFavorArray(GameCore::PlayerTypes tPlayer, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & outputCosts) const {
    throw "TODO: reconstruct 0x280b9b0";
}
// XP2 pending 0x280cb60
int GameCore::Cache::Congress::Manager::GetTurnsUntilSpecialMeeting() const {
    throw "TODO: reconstruct 0x280cb60";
}
// XP2 pending 0x280c210
int GameCore::Cache::Congress::Manager::GetTurnsUntilMeeting() const {
    throw "TODO: reconstruct 0x280c210";
}
// XP2 pending 0x280c220
GameCore::FixedPoint GameCore::Cache::Congress::Manager::GetTurnPercentage() const {
    throw "TODO: reconstruct 0x280c220";
}
// XP2 pending 0x280c270
bool GameCore::Cache::Congress::Manager::IsInSession() const {
    throw "TODO: reconstruct 0x280c270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Congress::Manager::ReviewItemReturn
// XP2 pending 0x27ba980
GameCore::Cache::Congress::Manager::ReviewItemReturn::~ReviewItemReturn() {
    throw "TODO: reconstruct 0x27ba980";
}
// XP2 pending 0x280cf70
GameCore::Cache::Congress::Manager::ReviewItemReturn::ReviewItemReturn() {
    throw "TODO: reconstruct 0x280cf70";
}
// XP2 pending 0x280d5b0
GameCore::Cache::Congress::Manager::ReviewItemReturn::ReviewItemReturn(const GameCore::Cache::Congress::Manager::ReviewItemReturn &) {
    throw "TODO: reconstruct 0x280d5b0";
}
// XP2 pending 0x280d710
GameCore::Cache::Congress::Manager::ReviewItemReturn::ReviewItemReturn(GameCore::Cache::Congress::Manager::ReviewItemReturn &&) {
    throw "TODO: reconstruct 0x280d710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Congress::Manager::Values
// XP2 pending 0x280cca0
GameCore::Cache::Congress::Manager::Values::Values() {
    throw "TODO: reconstruct 0x280cca0";
}
// XP2 pending 0x280ccb0
GameCore::Cache::Congress::Manager::Values::~Values() {
    throw "TODO: reconstruct 0x280ccb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Congress::Manager::WorldCongressInfoCache
// XP2 pending 0x280d0d0
GameCore::Cache::Congress::Manager::WorldCongressInfoCache::WorldCongressInfoCache() {
    throw "TODO: reconstruct 0x280d0d0";
}
// XP2 pending 0x280d0f0
GameCore::Cache::Congress::Manager::WorldCongressInfoCache::~WorldCongressInfoCache() {
    throw "TODO: reconstruct 0x280d0f0";
}
#endif // XP2 scaffold
