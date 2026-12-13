
#if 0 // XP2 scaffold
// GameCore::AI::Planning::Instance
// XP2 pending 0x21bbda0
GameCore::AI::Planning::Instance::Instance(const GameCore::AI::Planning::Instance &) {
    throw "TODO: reconstruct 0x21bbda0";
}
// XP2 pending 0x21b79b0
GameCore::AI::Planning::Instance::Instance() {
    throw "TODO: reconstruct 0x21b79b0";
}
// XP2 pending 0x21b7a00
GameCore::AI::Planning::Instance::~Instance() {
    throw "TODO: reconstruct 0x21b7a00";
}
// XP2 pending 0x21b7a30
void GameCore::AI::Planning::Instance::Initialize(GameCore::Unit::Instance * unit, const GameCore::AI::Targets & targets, int numTurns) {
    throw "TODO: reconstruct 0x21b7a30";
}
// XP2 pending 0x21b7c20
void GameCore::AI::Planning::Instance::Reinitialize(const GameCore::AI::Targets & targets, int numTurns) {
    throw "TODO: reconstruct 0x21b7c20";
}
// XP2 pending 0x21b7cc0
void GameCore::AI::Planning::Instance::Execute() {
    throw "TODO: reconstruct 0x21b7cc0";
}
// XP2 pending 0x21b8200
void GameCore::AI::Planning::Instance::AddReachablePosition(const GameCore::PlotCoord & location, const GameCore::PlotCoord & parent, uint numTurns, GameCore::FixedPoint movesRemaining, bool combatOnly) {
    throw "TODO: reconstruct 0x21b8200";
}
// XP2 pending 0x21b88f0
bool GameCore::AI::Planning::Instance::IsUnit(GameCore::IDType id) const {
    throw "TODO: reconstruct 0x21b88f0";
}
// XP2 pending 0x21b8910
bool GameCore::AI::Planning::Instance::CanReach(const GameCore::PlotCoord & location, uint numTurns, bool movesRemain, uint distance, GameCore::PlotCoord * goodLocation) const {
    throw "TODO: reconstruct 0x21b8910";
}
// XP2 pending 0x21b8a70
bool GameCore::AI::Planning::Instance::TurnsTo(const GameCore::PlotCoord & location, uint & numTurns, GameCore::FixedPoint & movesLeft) const {
    throw "TODO: reconstruct 0x21b8a70";
}
// XP2 pending 0x21a36f0
bool GameCore::AI::Planning::Instance::HasPotentialKill() const {
    throw "TODO: reconstruct 0x21a36f0";
}
// XP2 pending 0x294a970
bool GameCore::AI::Planning::Instance::GetsCombatInfo() const {
    throw "TODO: reconstruct 0x294a970";
}
// XP2 pending 0x213ca10
GameCore::AI::Planning::Instance::const_iterator GameCore::AI::Planning::Instance::begin() const {
    throw "TODO: reconstruct 0x213ca10";
}
// XP2 pending 0x213ca20
GameCore::AI::Planning::Instance::const_iterator GameCore::AI::Planning::Instance::end() const {
    throw "TODO: reconstruct 0x213ca20";
}
// XP2 pending 0x21b9d90
size_t GameCore::AI::Planning::Instance::size() const {
    throw "TODO: reconstruct 0x21b9d90";
}
// XP2 pending 0x21b9d80
const GameCore::Unit::Instance * GameCore::AI::Planning::Instance::GetUnit() const {
    throw "TODO: reconstruct 0x21b9d80";
}
// XP2 pending 0x21a39d0
const GameCore::AI::Planning::Instance::TargetPlanning & GameCore::AI::Planning::Instance::GetPotentialTargets() const {
    throw "TODO: reconstruct 0x21a39d0";
}
// XP2 pending 0x21b8b00
const GameCore::AI::Planning::Instance::TargetInformation * GameCore::AI::Planning::Instance::TargetInfo(GameCore::Player::ComponentID id, GameCore::AI::AiTargetType targetType) const {
    throw "TODO: reconstruct 0x21b8b00";
}
// XP2 pending 0x21b7820
AutoVariableString GameCore::AI::Planning::Instance::toString() const {
    throw "TODO: reconstruct 0x21b7820";
}
// XP2 pending 0x21b7d20
void GameCore::AI::Planning::Instance::DoCombatSimulations() {
    throw "TODO: reconstruct 0x21b7d20";
}
// XP2 pending 0x21b7c50
void GameCore::AI::Planning::Instance::UpdateCachedValues() {
    throw "TODO: reconstruct 0x21b7c50";
}
// XP2 pending 0x21b7a90
void GameCore::AI::Planning::Instance::SetupTargets(const GameCore::AI::Targets & targets) {
    throw "TODO: reconstruct 0x21b7a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Planning::Instance::MoveInformation
// XP2 pending 0x21ba120
GameCore::AI::Planning::Instance::MoveInformation::MoveInformation(GameCore::AI::Planning::Instance::MoveInformation &&) {
    throw "TODO: reconstruct 0x21ba120";
}
// XP2 pending 0x21ba370
GameCore::AI::Planning::Instance::MoveInformation::MoveInformation() {
    throw "TODO: reconstruct 0x21ba370";
}
// XP2 pending 0x21bbfa0
GameCore::AI::Planning::Instance::MoveInformation::MoveInformation(const GameCore::AI::Planning::Instance::MoveInformation &) {
    throw "TODO: reconstruct 0x21bbfa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Planning::Instance::TargetInformation
// XP2 pending 0x21ba290
GameCore::AI::Planning::Instance::TargetInformation::TargetInformation(GameCore::AI::Planning::Instance::TargetInformation &&) {
    throw "TODO: reconstruct 0x21ba290";
}
// XP2 pending 0x21bc050
GameCore::AI::Planning::Instance::TargetInformation::TargetInformation(const GameCore::AI::Planning::Instance::TargetInformation &) {
    throw "TODO: reconstruct 0x21bc050";
}
// XP2 pending 0x21b9870
GameCore::AI::Planning::Instance::TargetInformation::TargetInformation() {
    throw "TODO: reconstruct 0x21b9870";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Planning::Manager
// XP2 pending 0x21b8b80
GameCore::AI::Planning::Manager::Manager() {
    throw "TODO: reconstruct 0x21b8b80";
}
// XP2 pending 0x21b8ce0
GameCore::AI::Planning::Manager::~Manager() {
    throw "TODO: reconstruct 0x21b8ce0";
}
// XP2 pending 0x21b8d20
bool GameCore::AI::Planning::Manager::Initialize(GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x21b8d20";
}
// XP2 pending 0x21b8d50
bool GameCore::AI::Planning::Manager::IsInitialized() const {
    throw "TODO: reconstruct 0x21b8d50";
}
// XP2 pending 0x21b8d60
void GameCore::AI::Planning::Manager::Uninitialize() {
    throw "TODO: reconstruct 0x21b8d60";
}
// XP2 pending 0x21b9280
void GameCore::AI::Planning::Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    throw "TODO: reconstruct 0x21b9280";
}
// XP2 pending 0x21b9400
void GameCore::AI::Planning::Manager::DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority) {
    throw "TODO: reconstruct 0x21b9400";
}
// XP2 pending 0x21b94b0
void GameCore::AI::Planning::Manager::OnWarDeclared() {
    throw "TODO: reconstruct 0x21b94b0";
}
// XP2 pending 0x21b7720
void GameCore::AI::Planning::Manager::InitArchive() {
    throw "TODO: reconstruct 0x21b7720";
}
// XP2 pending 0x21b7600
void GameCore::AI::Planning::Manager::InitializeSignals() {
    throw "TODO: reconstruct 0x21b7600";
}
// XP2 pending 0x21b8de0
void GameCore::AI::Planning::Manager::RunPlanningJobs() {
    throw "TODO: reconstruct 0x21b8de0";
}
// XP2 pending 0x21b9040
void GameCore::AI::Planning::Manager::LogPlanningOutput() const {
    throw "TODO: reconstruct 0x21b9040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Planning::UnitPlanningJob
// XP2 pending 0x21bc6c0
GameCore::AI::Planning::UnitPlanningJob::UnitPlanningJob(GameCore::AI::Planning::UnitPlanningJob &&) {
    throw "TODO: reconstruct 0x21bc6c0";
}
// XP2 pending 0x21bc6f0
GameCore::AI::Planning::UnitPlanningJob::~UnitPlanningJob() {
    throw "TODO: reconstruct 0x21bc6f0";
}
// XP2 pending 0x21bc630
GameCore::AI::Planning::UnitPlanningJob::UnitPlanningJob() {
    throw "TODO: reconstruct 0x21bc630";
}
// XP2 pending 0x21b9ce0
void GameCore::AI::Planning::UnitPlanningJob::Intialize(GameCore::AI::Planning::InstanceArray * planners, GameCore::AI::Planning::PlannerInUseVector * availablePlanners) {
    throw "TODO: reconstruct 0x21b9ce0";
}
// XP2 pending 0x21bc710
void GameCore::AI::Planning::UnitPlanningJob::Execute(const uint32 nThreadID) {
    throw "TODO: reconstruct 0x21bc710";
}
#endif // XP2 scaffold
