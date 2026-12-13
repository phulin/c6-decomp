
#if 0 // XP2 scaffold
// GameCore::AI::AiTarget
// XP2 pending 0x20e2ed0
GameCore::AI::AiTarget::AiTarget(const GameCore::AI::AiTarget &) {
    throw "TODO: reconstruct 0x20e2ed0";
}
// XP2 pending 0x20e30d0
GameCore::AI::AiTarget::AiTarget(GameCore::AI::AiTarget &&) {
    throw "TODO: reconstruct 0x20e30d0";
}
// XP2 pending 0x21a86f0
GameCore::AI::AiTarget::AiTarget() {
    throw "TODO: reconstruct 0x21a86f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ExplorationInfo
// XP2 pending 0x21ac7e0
GameCore::AI::ExplorationInfo::ExplorationInfo(uint cells) {
    throw "TODO: reconstruct 0x21ac7e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TargetList
// XP2 pending 0x21a8c80
GameCore::AI::TargetList::TargetList() {
    throw "TODO: reconstruct 0x21a8c80";
}
// XP2 pending 0x21a8ce0
GameCore::AI::TargetList::TargetList(GameCore::AI::TargetList && rhs) {
    throw "TODO: reconstruct 0x21a8ce0";
}
// XP2 pending 0x21a8d30
GameCore::AI::TargetList & GameCore::AI::TargetList::operator=(GameCore::AI::TargetList && rhs) {
    throw "TODO: reconstruct 0x21a8d30";
}
// XP2 pending 0x21ad8c0
GameCore::AI::TargetList & GameCore::AI::TargetList::operator=(const GameCore::AI::TargetList & rhs) {
    throw "TODO: reconstruct 0x21ad8c0";
}
// XP2 pending 0x21a8ca0
GameCore::AI::TargetList::~TargetList() {
    throw "TODO: reconstruct 0x21a8ca0";
}
// XP2 pending 0x21a8cc0
GameCore::AI::TargetList::~TargetList() {
    throw "TODO: reconstruct 0x21a8cc0";
}
// XP2 pending 0x21acb30
GameCore::AI::TargetList::iterator GameCore::AI::TargetList::begin() {
    throw "TODO: reconstruct 0x21acb30";
}
// XP2 pending 0x20e2eb0
GameCore::AI::TargetList::const_iterator GameCore::AI::TargetList::begin() const {
    throw "TODO: reconstruct 0x20e2eb0";
}
// XP2 pending 0x21acb40
GameCore::AI::TargetList::iterator GameCore::AI::TargetList::end() {
    throw "TODO: reconstruct 0x21acb40";
}
// XP2 pending 0x20e2ec0
GameCore::AI::TargetList::const_iterator GameCore::AI::TargetList::end() const {
    throw "TODO: reconstruct 0x20e2ec0";
}
// XP2 pending 0x20def50
unsigned int GameCore::AI::TargetList::size() const {
    throw "TODO: reconstruct 0x20def50";
}
// XP2 pending 0x21ac5f0
void GameCore::AI::TargetList::reserve(uint elements) {
    throw "TODO: reconstruct 0x21ac5f0";
}
// XP2 pending 0x21ac690
void GameCore::AI::TargetList::clear() {
    throw "TODO: reconstruct 0x21ac690";
}
// XP2 pending 0x21ac990
void GameCore::AI::TargetList::push_back(GameCore::AI::AiTarget & target) {
    throw "TODO: reconstruct 0x21ac990";
}
// XP2 pending 0x26f4a90
const GameCore::AI::AiTarget & GameCore::AI::TargetList::operator[](unsigned int i) const {
    throw "TODO: reconstruct 0x26f4a90";
}
// XP2 pending 0x21a8680
AutoVariableString GameCore::AI::TargetList::toString() const {
    throw "TODO: reconstruct 0x21a8680";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Targets
// XP2 pending 0x21a8720
GameCore::AI::Targets::Targets() {
    throw "TODO: reconstruct 0x21a8720";
}
// XP2 pending 0x21a8d50
GameCore::AI::Targets::~Targets() {
    throw "TODO: reconstruct 0x21a8d50";
}
// XP2 pending 0x21a8e60
bool GameCore::AI::Targets::Initialize(GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x21a8e60";
}
// XP2 pending 0x21a8f80
bool GameCore::AI::Targets::IsInitialized() const {
    throw "TODO: reconstruct 0x21a8f80";
}
// XP2 pending 0x21a8f90
void GameCore::AI::Targets::Uninitialize() {
    throw "TODO: reconstruct 0x21a8f90";
}
// XP2 pending 0x21a9150
void GameCore::AI::Targets::InitializePostLoad() {
    throw "TODO: reconstruct 0x21a9150";
}
// XP2 pending 0x213c9c0
int GameCore::AI::Targets::GetReleaseTurn() const {
    throw "TODO: reconstruct 0x213c9c0";
}
// XP2 pending 0x21ab6f0
GameCore::AI::CivKnowledge & GameCore::AI::Targets::EditKnowledgeBase() {
    throw "TODO: reconstruct 0x21ab6f0";
}
// XP2 pending 0x21aa8a0
const GameCore::AI::CivKnowledge & GameCore::AI::Targets::GetKnowledgeBase() const {
    throw "TODO: reconstruct 0x21aa8a0";
}
// XP2 pending 0x21ab700
float GameCore::AI::Targets::GetRegionPercentRevealed(GameCore::IDType regionId) const {
    throw "TODO: reconstruct 0x21ab700";
}
// XP2 pending 0x21ab790
float GameCore::AI::Targets::GetAreaPercentRevealed(GameCore::IDType areaId) const {
    throw "TODO: reconstruct 0x21ab790";
}
// XP2 pending 0x21ab820
int GameCore::AI::Targets::NumNotVisibleTiles() const {
    throw "TODO: reconstruct 0x21ab820";
}
// XP2 pending 0x21ab8b0
int GameCore::AI::Targets::NumUnrevealedTiles() const {
    throw "TODO: reconstruct 0x21ab8b0";
}
// XP2 pending 0x21a9160
void GameCore::AI::Targets::CollectTargets() {
    throw "TODO: reconstruct 0x21a9160";
}
// XP2 pending 0x21aa9b0
void GameCore::AI::Targets::UpdateKnowledgeBase(GameCore::AI::Control::ControlPriority priority) {
    throw "TODO: reconstruct 0x21aa9b0";
}
// XP2 pending 0x21aaeb0
void GameCore::AI::Targets::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    throw "TODO: reconstruct 0x21aaeb0";
}
// XP2 pending 0x21aaf20
bool GameCore::AI::Targets::DoTurn(GameCore::AI::Control::ControlPriority priority) {
    throw "TODO: reconstruct 0x21aaf20";
}
// XP2 pending 0x2171630
const Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Targets::GetOperationStartPoints() const {
    throw "TODO: reconstruct 0x2171630";
}
// XP2 pending 0x20def40
const GameCore::AI::TargetList & GameCore::AI::Targets::GetTargetList() const {
    throw "TODO: reconstruct 0x20def40";
}
// XP2 pending 0x213cc70
GameCore::AI::Targets::const_iterator GameCore::AI::Targets::begin() const {
    throw "TODO: reconstruct 0x213cc70";
}
// XP2 pending 0x213cc80
GameCore::AI::Targets::const_iterator GameCore::AI::Targets::end() const {
    throw "TODO: reconstruct 0x213cc80";
}
// XP2 pending 0x213ce60
const char * GameCore::AI::Targets::TargetName(const GameCore::AI::AiTargetType & type) {
    throw "TODO: reconstruct 0x213ce60";
}
// XP2 pending 0x21aaf90
void GameCore::AI::Targets::CityDestroyed(GameCore::City::Instance * city) {
    throw "TODO: reconstruct 0x21aaf90";
}
// XP2 pending 0x21ab060
void GameCore::AI::Targets::UnitCaptured(GameCore::AI::AiEvent aiEvent, GameCore::AI::GameModifierAnalysis * trigger) {
    throw "TODO: reconstruct 0x21ab060";
}
// XP2 pending 0x21ab1a0
void GameCore::AI::Targets::UnitKilled(const GameCore::Combat::Results & results) {
    throw "TODO: reconstruct 0x21ab1a0";
}
// XP2 pending 0x21ab510
void GameCore::AI::Targets::UnitCreated(GameCore::Unit::Instance * unit, GameCore::IDType cityId) {
    throw "TODO: reconstruct 0x21ab510";
}
// XP2 pending 0x21ab5a0
void GameCore::AI::Targets::WarStarted(GameCore::Player::Instance * a, GameCore::Player::Instance * b, GameCore::WarTypes war, bool bIsJointWar) {
    throw "TODO: reconstruct 0x21ab5a0";
}
// XP2 pending 0x21ab630
void GameCore::AI::Targets::RevealedPlot(const GameCore::Unit::Instance * unit, const GameCore::Map::Plot::Instance * plot) {
    throw "TODO: reconstruct 0x21ab630";
}
// XP2 pending 0x21ab6b0
void GameCore::AI::Targets::PlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes eReason) {
    throw "TODO: reconstruct 0x21ab6b0";
}
// XP2 pending 0x21aa8b0
void GameCore::AI::Targets::PrioritizeCivilianEscorts() {
    throw "TODO: reconstruct 0x21aa8b0";
}
// XP2 pending 0x21a7d80
void GameCore::AI::Targets::PrioritizeUnitsNearMyCities() {
    throw "TODO: reconstruct 0x21a7d80";
}
// XP2 pending 0x21a7c00
void GameCore::AI::Targets::PrioritizeUnitsNearCamps() {
    throw "TODO: reconstruct 0x21a7c00";
}
// XP2 pending 0x21a8570
void GameCore::AI::Targets::InitArchive() {
    throw "TODO: reconstruct 0x21a8570";
}
// XP2 pending 0x21a7f20
void GameCore::AI::Targets::InitializeSignals() {
    throw "TODO: reconstruct 0x21a7f20";
}
#endif // XP2 scaffold
