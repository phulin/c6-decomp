
#if 0 // XP2 scaffold
// GameCore::Game::NameManager
// XP2 pending 0x2a02570
GameCore::Game::NameManager::~NameManager() {
    throw "TODO: reconstruct 0x2a02570";
}
// XP2 pending 0x2a025b0
GameCore::Game::NameManager::~NameManager() {
    throw "TODO: reconstruct 0x2a025b0";
}
// XP2 pending 0x29ff870
const GameCore::Game::NameManager & GameCore::Game::NameManager::Get() {
    throw "TODO: reconstruct 0x29ff870";
}
// XP2 pending 0x29ff890
GameCore::Game::NameManager & GameCore::Game::NameManager::Edit() {
    throw "TODO: reconstruct 0x29ff890";
}
// XP2 pending 0x29ff8b0
void GameCore::Game::NameManager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    throw "TODO: reconstruct 0x29ff8b0";
}
// XP2 pending 0x29ff930
GameCore::Game::NameManager * GameCore::Game::NameManager::CreateComponent() {
    throw "TODO: reconstruct 0x29ff930";
}
// XP2 pending 0x29ff9a0
GameCore::Game::NameManager::NameManager() {
    throw "TODO: reconstruct 0x29ff9a0";
}
// XP2 pending 0x29ffad0
void GameCore::Game::NameManager::Initialize(GameCore::Game::IInstance * pkParent) {
    throw "TODO: reconstruct 0x29ffad0";
}
// XP2 pending 0x29ffca0
void GameCore::Game::NameManager::Uninitialize() {
    throw "TODO: reconstruct 0x29ffca0";
}
// XP2 pending 0x29ffd10
void GameCore::Game::NameManager::Reset() {
    throw "TODO: reconstruct 0x29ffd10";
}
// XP2 pending 0x29ffd40
void GameCore::Game::NameManager::GenerateCityName(const GameCore::Player::Instance & player, bool isCapital, const GameCore::PlotCoord & location, GameCore::LocalizationString & name) {
    throw "TODO: reconstruct 0x29ffd40";
}
// XP2 pending 0x2a00c30
bool GameCore::Game::NameManager::GetUnitNamePart(const GameCore::Unit::Instance &, uint uiPart, GameCore::LocalizationString & out, GameCore::Random::RandomNumberDelegate rndFcn) {
    throw "TODO: reconstruct 0x2a00c30";
}
// XP2 pending 0x2a00d20
uint GameCore::Game::NameManager::GetUnitNamePrefix(const GameCore::Unit::Instance & unit) {
    throw "TODO: reconstruct 0x2a00d20";
}
// XP2 pending 0x2a00da0
uint GameCore::Game::NameManager::GetUnitNameSuffix(const GameCore::Unit::Instance & unit) {
    throw "TODO: reconstruct 0x2a00da0";
}
// XP2 pending 0x2a00eb0
bool GameCore::Game::NameManager::GenerateUnitName(const GameCore::Unit::Instance & unit, uint uiUnitNamePrefix, uint uiUnitNameSuffix, GameCore::LocalizationString & out, GameCore::Random::RandomNumberDelegate rndFcn) {
    throw "TODO: reconstruct 0x2a00eb0";
}
// XP2 pending 0x2a01040
bool GameCore::Game::NameManager::GenerateUnitName(const GameCore::Unit::Instance & unit, GameCore::LocalizationString & out, GameCore::Random::RandomNumberDelegate rndFcn) {
    throw "TODO: reconstruct 0x2a01040";
}
// XP2 pending 0x2a00150
void GameCore::Game::NameManager::MarkCityNamedAsUsed(const GameCore::LocalizationString & cityName) {
    throw "TODO: reconstruct 0x2a00150";
}
// XP2 pending 0x2a00aa0
void GameCore::Game::NameManager::MarkCityNamedAsUnused(const GameCore::LocalizationString & cityName) {
    throw "TODO: reconstruct 0x2a00aa0";
}
// XP2 pending 0x29ffe40
bool GameCore::Game::NameManager::GenerateCityName(const char * szCivilization, const char * szLeader, const char * szContinent, bool isCapital, int32_t randomDepth, GameCore::LocalizationString & cityName) {
    throw "TODO: reconstruct 0x29ffe40";
}
// XP2 pending 0x29fff70
bool GameCore::Game::NameManager::FindCapitalCityName(Database::IDatabaseConnection1 * db, bool isCapital, const char * szCivilization, const char * szLeader, GameCore::LocalizationString & name) {
    throw "TODO: reconstruct 0x29fff70";
}
// XP2 pending 0x2a00190
void GameCore::Game::NameManager::GetPossibleCityNames(Database::IDatabaseConnection1 * db, const char * szCivilization, const char * szLeader, const char * szContinent, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & collection) {
    throw "TODO: reconstruct 0x2a00190";
}
// XP2 pending 0x2a00570
bool GameCore::Game::NameManager::GetFirstUnusedCivilizationCityName(Database::IDatabaseConnection1 * db, const char * szContinent, GameCore::LocalizationString & name) {
    throw "TODO: reconstruct 0x2a00570";
}
// XP2 pending 0x2a00560
bool GameCore::Game::NameManager::CanUseUnusedCivilizationCityNames() const {
    throw "TODO: reconstruct 0x2a00560";
}
// XP2 pending 0x2a00460
void GameCore::Game::NameManager::RemoveDuplicates(Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & names) const {
    throw "TODO: reconstruct 0x2a00460";
}
// XP2 pending 0x2a004b0
void GameCore::Game::NameManager::RemoveCityNamesInUse(Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & names) const {
    throw "TODO: reconstruct 0x2a004b0";
}
// XP2 pending 0x2a00980
bool GameCore::Game::NameManager::CityNameWasUsed(const GameCore::LocalizationString & cityName) const {
    throw "TODO: reconstruct 0x2a00980";
}
// XP2 pending 0x2a00500
bool GameCore::Game::NameManager::PickWeightedRandomName(Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & collection, int32_t maxRandomDepth, GameCore::LocalizationString & name) {
    throw "TODO: reconstruct 0x2a00500";
}
// XP2 pending 0x2a00b40
bool GameCore::Game::NameManager::PickWeightedRandomName(const Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & collection, GameCore::LocalizationString & name) {
    throw "TODO: reconstruct 0x2a00b40";
}
#endif // XP2 scaffold
