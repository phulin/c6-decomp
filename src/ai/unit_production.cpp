
#if 0 // XP2 scaffold
// GameCore::AI::UnitEfficiencyInfo
// XP2 pending 0x1ff8680
GameCore::AI::UnitEfficiencyInfo::~UnitEfficiencyInfo() {
    throw "TODO: reconstruct 0x1ff8680";
}
// XP2 pending 0x1ffb0c0
GameCore::AI::UnitEfficiencyInfo::UnitEfficiencyInfo(GameCore::AI::UnitEfficiencyInfo &&) {
    throw "TODO: reconstruct 0x1ffb0c0";
}
// XP2 pending 0x2134660
GameCore::AI::UnitEfficiencyInfo::UnitEfficiencyInfo(const GameCore::AI::UnitEfficiencyInfo &) {
    throw "TODO: reconstruct 0x2134660";
}
// XP2 pending 0x21c2090
GameCore::AI::UnitEfficiencyInfo & GameCore::AI::UnitEfficiencyInfo::operator=(GameCore::AI::UnitEfficiencyInfo &&) {
    throw "TODO: reconstruct 0x21c2090";
}
// XP2 pending 0x21c2b10
GameCore::AI::UnitEfficiencyInfo & GameCore::AI::UnitEfficiencyInfo::operator=(const GameCore::AI::UnitEfficiencyInfo &) {
    throw "TODO: reconstruct 0x21c2b10";
}
// XP2 pending 0x1ffb550
GameCore::AI::UnitEfficiencyInfo::UnitEfficiencyInfo() {
    throw "TODO: reconstruct 0x1ffb550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitEfficiencyManager
// XP2 pending 0x21bcda0
GameCore::AI::UnitEfficiencyManager::UnitEfficiencyManager() {
    throw "TODO: reconstruct 0x21bcda0";
}
// XP2 pending 0x21bcdd0
GameCore::AI::UnitEfficiencyManager::~UnitEfficiencyManager() {
    throw "TODO: reconstruct 0x21bcdd0";
}
// XP2 pending 0x21bce40
GameCore::AI::UnitEfficiencyManager::~UnitEfficiencyManager() {
    throw "TODO: reconstruct 0x21bce40";
}
// XP2 pending 0x21bce60
void GameCore::AI::UnitEfficiencyManager::Initialize() {
    throw "TODO: reconstruct 0x21bce60";
}
// XP2 pending 0x21bcdf0
void GameCore::AI::UnitEfficiencyManager::Uninitialize() {
    throw "TODO: reconstruct 0x21bcdf0";
}
// XP2 pending 0x21bcfe0
void GameCore::AI::UnitEfficiencyManager::Execute(const uint32 nThreadID) {
    throw "TODO: reconstruct 0x21bcfe0";
}
// XP2 pending 0x21bde50
GameCore::FixedPoint GameCore::AI::UnitEfficiencyManager::GetEfficiency(GameCore::UnitTypes aggressor, GameCore::UnitTypes defender) const {
    throw "TODO: reconstruct 0x21bde50";
}
// XP2 pending 0x21bde70
bool GameCore::AI::UnitEfficiencyManager::HasAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType) const {
    throw "TODO: reconstruct 0x21bde70";
}
// XP2 pending 0x21bcff0
void GameCore::AI::UnitEfficiencyManager::CalculateEfficiencies() {
    throw "TODO: reconstruct 0x21bcff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitProduction
// XP2 pending 0x2134550
GameCore::AI::UnitProduction & GameCore::AI::UnitProduction::operator=(const GameCore::AI::UnitProduction &) {
    throw "TODO: reconstruct 0x2134550";
}
// XP2 pending 0x21bde90
GameCore::AI::UnitProduction::UnitProduction() {
    throw "TODO: reconstruct 0x21bde90";
}
// XP2 pending 0x21bdec0
GameCore::AI::UnitProduction::~UnitProduction() {
    throw "TODO: reconstruct 0x21bdec0";
}
// XP2 pending 0x21bdee0
void GameCore::AI::UnitProduction::Initialize(GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x21bdee0";
}
// XP2 pending 0x21bdef0
void GameCore::AI::UnitProduction::Uninitialize() {
    throw "TODO: reconstruct 0x21bdef0";
}
// XP2 pending 0x21bdf00
void GameCore::AI::UnitProduction::CalculateBestUnits() {
    throw "TODO: reconstruct 0x21bdf00";
}
// XP2 pending 0x21bee70
void GameCore::AI::UnitProduction::Reset() {
    throw "TODO: reconstruct 0x21bee70";
}
// XP2 pending 0x21bee80
bool GameCore::AI::UnitProduction::IsReady() const {
    throw "TODO: reconstruct 0x21bee80";
}
// XP2 pending 0x21bf5b0
GameCore::UnitTypes GameCore::AI::UnitProduction::GetBestUnitWith(GameCore::UnitAITypes unitType) const {
    throw "TODO: reconstruct 0x21bf5b0";
}
// XP2 pending 0x21bfb80
GameCore::UnitTypes GameCore::AI::UnitProduction::GetBestUnitWith(GameCore::UnitAITypes unitType1, GameCore::UnitAITypes unitType2) const {
    throw "TODO: reconstruct 0x21bfb80";
}
// XP2 pending 0x21beea0
GameCore::UnitTypes GameCore::AI::UnitProduction::GetBestUnitWith(Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > desiredUnitTagHash, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > forbiddenUnitTagHash, GameCore::PlayerTypes enemy) const {
    throw "TODO: reconstruct 0x21beea0";
}
// XP2 pending 0x21bfd00
bool GameCore::AI::UnitProduction::HasUnitTagHashes(GameCore::UnitTypes unit, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > desiredUnitTagHash, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > forbiddenUnitTagHash) {
    throw "TODO: reconstruct 0x21bfd00";
}
// XP2 pending 0x21bf500
GameCore::UnitTypes GameCore::AI::UnitProduction::GetBestUnitWith(uint unitTagHash) const {
    throw "TODO: reconstruct 0x21bf500";
}
// XP2 pending 0x21bf7b0
bool GameCore::AI::UnitProduction::IsUnitOfConcern(GameCore::UnitTypes unit, bool ignoreObsoleteUnits) const {
    throw "TODO: reconstruct 0x21bf7b0";
}
// XP2 pending 0x21bf840
bool GameCore::AI::UnitProduction::IsObsoleteUnitOfConcern(GameCore::UnitTypes unit) const {
    throw "TODO: reconstruct 0x21bf840";
}
// XP2 pending 0x21bf8c0
GameCore::FixedPoint GameCore::AI::UnitProduction::GetUnitEfficiencyAgainstEnemy(GameCore::UnitTypes unit) const {
    throw "TODO: reconstruct 0x21bf8c0";
}
// XP2 pending 0x21bf970
GameCore::FixedPoint GameCore::AI::UnitProduction::GetUnitEfficiency(GameCore::UnitTypes unit) const {
    throw "TODO: reconstruct 0x21bf970";
}
// XP2 pending 0x21bfa20
void GameCore::AI::UnitProduction::CalculateBestUnitsInCity(const GameCore::City::Instance * city, GameCore::AI::EfficiencyInfoList & efficiencies) const {
    throw "TODO: reconstruct 0x21bfa20";
}
// XP2 pending 0x20dfff0
GameCore::AI::UnitProduction::const_iterator GameCore::AI::UnitProduction::begin() const {
    throw "TODO: reconstruct 0x20dfff0";
}
// XP2 pending 0x20e0000
GameCore::AI::UnitProduction::const_iterator GameCore::AI::UnitProduction::end() const {
    throw "TODO: reconstruct 0x20e0000";
}
// XP2 pending 0x21bfc80
GameCore::UnitAITypes GameCore::AI::UnitProduction::DefaultUnitAi(GameCore::UnitTypes unit) {
    throw "TODO: reconstruct 0x21bfc80";
}
// XP2 pending 0x21bf4a0
bool GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType) {
    throw "TODO: reconstruct 0x21bf4a0";
}
// XP2 pending 0x21c0030
void GameCore::AI::UnitProduction::Init(int numFlavors) {
    throw "TODO: reconstruct 0x21c0030";
}
// XP2 pending 0x21bedf0
bool GameCore::AI::UnitProduction::OffenseSort(const GameCore::AI::UnitEfficiencyInfo & a, const GameCore::AI::UnitEfficiencyInfo & b) {
    throw "TODO: reconstruct 0x21bedf0";
}
// XP2 pending 0x21c0040
bool GameCore::AI::UnitProduction::OffenseSortAgainst(const GameCore::AI::UnitEfficiencyInfo & a, const GameCore::AI::UnitEfficiencyInfo & b, GameCore::PlayerTypes enemy) {
    throw "TODO: reconstruct 0x21c0040";
}
// XP2 pending 0x21c0120
bool GameCore::AI::UnitProduction::DefenseSort(const GameCore::AI::UnitEfficiencyInfo & a, const GameCore::AI::UnitEfficiencyInfo & b) {
    throw "TODO: reconstruct 0x21c0120";
}
#endif // XP2 scaffold
