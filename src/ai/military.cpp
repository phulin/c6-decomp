
#if 0 // XP2 scaffold
// GameCore::AI::Military
// XP2 pending 0x2146900
GameCore::AI::Military::Military() {
    throw "TODO: reconstruct 0x2146900";
}
// XP2 pending 0x2147540
GameCore::AI::Military::~Military() {
    throw "TODO: reconstruct 0x2147540";
}
// XP2 pending 0x2147700
void GameCore::AI::Military::Initialize(GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x2147700";
}
// XP2 pending 0x214d2b0
void GameCore::AI::Military::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    throw "TODO: reconstruct 0x214d2b0";
}
// XP2 pending 0x2147880
void GameCore::AI::Military::Uninitialize() {
    throw "TODO: reconstruct 0x2147880";
}
// XP2 pending 0x2147a50
GameCore::AI::Operation::Operation * GameCore::AI::Military::StartMilitaryOperation(uint opHash, GameCore::PlotCoord target, bool allowInvalidStart) {
    throw "TODO: reconstruct 0x2147a50";
}
// XP2 pending 0x2147d40
GameCore::AI::Operation::Operation * GameCore::AI::Military::StartMilitaryOperation(const GameCore::AI::Operation::OperationDef & op, GameCore::PlayerTypes enemy, const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally) {
    throw "TODO: reconstruct 0x2147d40";
}
// XP2 pending 0x2147e70
GameCore::AI::Operation::Operation * GameCore::AI::Military::StartEmergencyOperation(uint operationTypeHash, const String::Basic & targetType, GameCore::PlayerTypes enemy, const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally) {
    throw "TODO: reconstruct 0x2147e70";
}
// XP2 pending 0x2148410
const GameCore::AI::Operation::Operation * GameCore::AI::Military::GetOperation(GameCore::IDType id) const {
    throw "TODO: reconstruct 0x2148410";
}
// XP2 pending 0x2148450
GameCore::AI::Operation::Operation * GameCore::AI::Military::EditOperation(GameCore::IDType id) {
    throw "TODO: reconstruct 0x2148450";
}
// XP2 pending 0x2148300
bool GameCore::AI::Military::HasActiveOperationAgainst(GameCore::PlayerTypes player, bool mustBeReady, GameCore::PlotCoord location, int range) const {
    throw "TODO: reconstruct 0x2148300";
}
// XP2 pending 0x2148490
bool GameCore::AI::Military::IsActivelyTargeting(const GameCore::PlotCoord & location) const {
    throw "TODO: reconstruct 0x2148490";
}
// XP2 pending 0x2148540
void GameCore::AI::Military::EndOperationsAgainst(GameCore::PlayerTypes player) {
    throw "TODO: reconstruct 0x2148540";
}
// XP2 pending 0x2148600
void GameCore::AI::Military::EndNonwarOperations() {
    throw "TODO: reconstruct 0x2148600";
}
// XP2 pending 0x21486f0
void GameCore::AI::Military::EndOperation(GameCore::IDType id) {
    throw "TODO: reconstruct 0x21486f0";
}
// XP2 pending 0x2148770
GameCore::FixedPoint GameCore::AI::Military::GetOperationAdvantage(GameCore::FixedPoint multiplier, const GameCore::Player::Instance * enemy, GameCore::FixedPoint enemyStrength) const {
    throw "TODO: reconstruct 0x2148770";
}
// XP2 pending 0x2148880
GameCore::FixedPoint GameCore::AI::Military::GetUnitPreference(GameCore::UnitPromotionClassTypes unitClass) const {
    throw "TODO: reconstruct 0x2148880";
}
// XP2 pending 0x2127f10
GameCore::FixedPoint GameCore::AI::Military::PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const {
    throw "TODO: reconstruct 0x2127f10";
}
// XP2 pending 0x210f9d0
Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Military::GetScoutUses() {
    throw "TODO: reconstruct 0x210f9d0";
}
// XP2 pending 0x2148990
bool GameCore::AI::Military::NeedsMoreMilitary() const {
    throw "TODO: reconstruct 0x2148990";
}
// XP2 pending 0x1fe4a80
bool GameCore::AI::Military::IsOnWarFooting() const {
    throw "TODO: reconstruct 0x1fe4a80";
}
// XP2 pending 0x21d6320
GameCore::TechTypes GameCore::AI::Military::GetDesiredTech() const {
    throw "TODO: reconstruct 0x21d6320";
}
// XP2 pending 0x206df40
int GameCore::AI::Military::GetRegionalStrengthOf(GameCore::PlayerTypes player) const {
    throw "TODO: reconstruct 0x206df40";
}
// XP2 pending 0x206da10
bool GameCore::AI::Military::HasAnalyzedForces() const {
    throw "TODO: reconstruct 0x206da10";
}
// XP2 pending 0x2702c10
const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Military::GetLevyCosts() const {
    throw "TODO: reconstruct 0x2702c10";
}
// XP2 pending 0x2702c20
const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Military::GetLevyValues() const {
    throw "TODO: reconstruct 0x2702c20";
}
// XP2 pending 0x21490f0
void GameCore::AI::Military::WarUpdateOps() {
    throw "TODO: reconstruct 0x21490f0";
}
// XP2 pending 0x21143c0
Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Military::GetAllowedOperationTypes() {
    throw "TODO: reconstruct 0x21143c0";
}
// XP2 pending 0x214c670
GameCore::AI::Operation::Operation * GameCore::AI::Military::GetOperationForTree(GameCore::IDType treeId) {
    throw "TODO: reconstruct 0x214c670";
}
// XP2 pending 0x208e970
const RecycledIDContainer<GameCore::AI::Operation::Operation, 8, 16> & GameCore::AI::Military::GetAllOperations() const {
    throw "TODO: reconstruct 0x208e970";
}
// XP2 pending 0x2149d00
void GameCore::AI::Military::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    throw "TODO: reconstruct 0x2149d00";
}
// XP2 pending 0x214c710
void GameCore::AI::Military::PrepareForWarWith(GameCore::PlayerTypes player, bool prepare) {
    throw "TODO: reconstruct 0x214c710";
}
// XP2 pending 0x208e930
bool GameCore::AI::Military::IsPreparingForWarWith(GameCore::PlayerTypes player) const {
    throw "TODO: reconstruct 0x208e930";
}
// XP2 pending 0x214c780
bool GameCore::AI::Military::HasOperationAgainst(GameCore::PlayerTypes player, bool mustBeReady, int unitRange, GameCore::AI::Operation::OPERATION_POINTS position) const {
    throw "TODO: reconstruct 0x214c780";
}
// XP2 pending 0x2c9ff00
void GameCore::AI::Military::AllowUnitConstruction(bool allow) {
    throw "TODO: reconstruct 0x2c9ff00";
}
// XP2 pending 0x1fe2650
bool GameCore::AI::Military::CanConstructUnits() const {
    throw "TODO: reconstruct 0x1fe2650";
}
// XP2 pending 0x214c940
void GameCore::AI::Military::SetRival(GameCore::PlayerTypes rival) {
    throw "TODO: reconstruct 0x214c940";
}
// XP2 pending 0x214c970
GameCore::IDType GameCore::AI::Military::StartScriptedOperationWithTargetAndRally(const char * operationName, GameCore::PlayerTypes enemy, int targetPlotIndex, int rallyPlotIndex) {
    throw "TODO: reconstruct 0x214c970";
}
// XP2 pending 0x214cd10
GameCore::IDType GameCore::AI::Military::StartScriptedOperation(const char * operationName, GameCore::PlayerTypes enemy) {
    throw "TODO: reconstruct 0x214cd10";
}
// XP2 pending 0x214ce70
void GameCore::AI::Military::SetScriptedTargetAndRally(GameCore::IDType operationId, int targetPlotIndex, int rallyPlotIndex) {
    throw "TODO: reconstruct 0x214ce70";
}
// XP2 pending 0x214d0e0
void GameCore::AI::Military::SetScriptedOperationReady(GameCore::IDType operationId) {
    throw "TODO: reconstruct 0x214d0e0";
}
// XP2 pending 0x214d100
void GameCore::AI::Military::AddUnitToScriptedOperation(GameCore::IDType operationId, GameCore::IDType unitId) {
    throw "TODO: reconstruct 0x214d100";
}
// XP2 pending 0x214d150
void GameCore::AI::Military::ScriptForceUpdateTargets() {
    throw "TODO: reconstruct 0x214d150";
}
// XP2 pending 0x214d170
FAutoArchive * GameCore::AI::Military::CreateOperation(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    throw "TODO: reconstruct 0x214d170";
}
// XP2 pending 0x214d200
bool GameCore::AI::Military::DestroyOperation(FAutoArchiveHeader & destroyArchive) {
    throw "TODO: reconstruct 0x214d200";
}
// XP2 pending 0x2146360
void GameCore::AI::Military::InitArchive() {
    throw "TODO: reconstruct 0x2146360";
}
// XP2 pending 0x2145be0
void GameCore::AI::Military::InitializeLists(const GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x2145be0";
}
// XP2 pending 0x214a100
GameCore::AI::OffTurnProcessingStatus GameCore::AI::Military::UpdateOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    throw "TODO: reconstruct 0x214a100";
}
// XP2 pending 0x214a360
void GameCore::AI::Military::AnalyzeForces() {
    throw "TODO: reconstruct 0x214a360";
}
// XP2 pending 0x214bcd0
void GameCore::AI::Military::AnalyzeExplorers() {
    throw "TODO: reconstruct 0x214bcd0";
}
// XP2 pending 0x214b9a0
void GameCore::AI::Military::AnalyzeDefenses() {
    throw "TODO: reconstruct 0x214b9a0";
}
// XP2 pending 0x21489c0
void GameCore::AI::Military::EvaluateNewOps() {
    throw "TODO: reconstruct 0x21489c0";
}
// XP2 pending 0x2148ff0
void GameCore::AI::Military::OnPlayerConnectionChanged(GameCore::PlayerTypes player) {
    throw "TODO: reconstruct 0x2148ff0";
}
// XP2 pending 0x21490a0
void GameCore::AI::Military::OnCityConquered(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city) {
    throw "TODO: reconstruct 0x21490a0";
}
// XP2 pending 0x2149190
void GameCore::AI::Military::UpdateOps() {
    throw "TODO: reconstruct 0x2149190";
}
// XP2 pending 0x2149ac0
void GameCore::AI::Military::UpgradeUnits() {
    throw "TODO: reconstruct 0x2149ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::MilitaryDefense
// XP2 pending 0x2146480
GameCore::AI::MilitaryDefense::MilitaryDefense() {
    throw "TODO: reconstruct 0x2146480";
}
// XP2 pending 0x21464e0
GameCore::AI::MilitaryDefense::MilitaryDefense(GameCore::AI::MilitaryDefense && other) {
    throw "TODO: reconstruct 0x21464e0";
}
// XP2 pending 0x2146560
GameCore::AI::MilitaryDefense & GameCore::AI::MilitaryDefense::operator=(GameCore::AI::MilitaryDefense && other) {
    throw "TODO: reconstruct 0x2146560";
}
// XP2 pending 0x2146610
GameCore::AI::MilitaryDefense::~MilitaryDefense() {
    throw "TODO: reconstruct 0x2146610";
}
// XP2 pending 0x2146640
GameCore::AI::MilitaryDefense::~MilitaryDefense() {
    throw "TODO: reconstruct 0x2146640";
}
// XP2 pending 0x2146660
void GameCore::AI::MilitaryDefense::Initialize(const GameCore::City::Instance * city) {
    throw "TODO: reconstruct 0x2146660";
}
// XP2 pending 0x21466a0
void GameCore::AI::MilitaryDefense::Initialize(const GameCore::Player::Instance * player, GameCore::IDType chokepointRegion) {
    throw "TODO: reconstruct 0x21466a0";
}
// XP2 pending 0x214f290
void GameCore::AI::MilitaryDefense::SetNeededDefenders(int num) {
    throw "TODO: reconstruct 0x214f290";
}
// XP2 pending 0x2159a50
bool GameCore::AI::MilitaryDefense::IsType(GameCore::AI::MilitaryDefense::DefenseType defType) const {
    throw "TODO: reconstruct 0x2159a50";
}
// XP2 pending 0x2159a60
GameCore::IDType GameCore::AI::MilitaryDefense::GetId() const {
    throw "TODO: reconstruct 0x2159a60";
}
// XP2 pending 0x21466c0
void GameCore::AI::MilitaryDefense::Execute(const uint threadId) {
    throw "TODO: reconstruct 0x21466c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::MilitaryDefense::Assignment
// XP2 pending 0x214fd80
GameCore::AI::MilitaryDefense::Assignment::Assignment(GameCore::AI::MilitaryDefense::Assignment &&) {
    throw "TODO: reconstruct 0x214fd80";
}
// XP2 pending 0x214fe20
GameCore::AI::MilitaryDefense::Assignment::Assignment() {
    throw "TODO: reconstruct 0x214fe20";
}
#endif // XP2 scaffold
