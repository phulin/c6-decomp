
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::CommonData
// XP2 pending 0x2d67310
void GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicU8 & kDest, const char * pszSource) {
    throw "TODO: reconstruct 0x2d67310";
}
// XP2 pending 0x2d681c0
GameCore::WorldBuilder::Mod::CommonData::CommonData() {
    throw "TODO: reconstruct 0x2d681c0";
}
// XP2 pending 0x2d681b0
void GameCore::WorldBuilder::Mod::CommonData::SetDirty(bool bState) {
    throw "TODO: reconstruct 0x2d681b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::LocalizationLanguageTable
// XP2 pending 0x2d68300
GameCore::WorldBuilder::Mod::LocalizationLanguageTable::~LocalizationLanguageTable() {
    throw "TODO: reconstruct 0x2d68300";
}
// XP2 pending 0x2d68550
GameCore::WorldBuilder::Mod::LocalizationLanguageTable::LocalizationLanguageTable(GameCore::WorldBuilder::Mod::LocalizationLanguageTable &&) {
    throw "TODO: reconstruct 0x2d68550";
}
// XP2 pending 0x2d67910
GameCore::WorldBuilder::Mod::LocalizationLanguageTable::LocalizationLanguageTable() {
    throw "TODO: reconstruct 0x2d67910";
}
// XP2 pending 0x2d465c0
const String::BasicU8 & GameCore::WorldBuilder::Mod::LocalizationLanguageTable::GetLocale() const {
    throw "TODO: reconstruct 0x2d465c0";
}
// XP2 pending 0x2d67930
bool GameCore::WorldBuilder::Mod::LocalizationLanguageTable::SetLocale(const char * szLocale) {
    throw "TODO: reconstruct 0x2d67930";
}
// XP2 pending 0x2d465d0
const GameCore::WorldBuilder::Mod::LocalizationPairs & GameCore::WorldBuilder::Mod::LocalizationLanguageTable::GetStrings() const {
    throw "TODO: reconstruct 0x2d465d0";
}
// XP2 pending 0x2d67940
bool GameCore::WorldBuilder::Mod::LocalizationLanguageTable::Add(const char * pszID, const char * pszString) {
    throw "TODO: reconstruct 0x2d67940";
}
// XP2 pending 0x2d67950
bool GameCore::WorldBuilder::Mod::LocalizationLanguageTable::SetByIndex(int iIndex, const char * pszID, const char * pszString) {
    throw "TODO: reconstruct 0x2d67950";
}
// XP2 pending 0x2d67960
bool GameCore::WorldBuilder::Mod::LocalizationLanguageTable::Remove(const char * pszID) {
    throw "TODO: reconstruct 0x2d67960";
}
// XP2 pending 0x2d67970
const char * GameCore::WorldBuilder::Mod::LocalizationLanguageTable::Find(const char * pszID) const {
    throw "TODO: reconstruct 0x2d67970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::LocalizationPair
// XP2 pending 0x2d68230
GameCore::WorldBuilder::Mod::LocalizationPair::~LocalizationPair() {
    throw "TODO: reconstruct 0x2d68230";
}
// XP2 pending 0x2d68510
GameCore::WorldBuilder::Mod::LocalizationPair::LocalizationPair(GameCore::WorldBuilder::Mod::LocalizationPair &&) {
    throw "TODO: reconstruct 0x2d68510";
}
// XP2 pending 0x2d67650
GameCore::WorldBuilder::Mod::LocalizationPair::LocalizationPair() {
    throw "TODO: reconstruct 0x2d67650";
}
// XP2 pending 0x2d465f0
const String::BasicU8 & GameCore::WorldBuilder::Mod::LocalizationPair::GetID() const {
    throw "TODO: reconstruct 0x2d465f0";
}
// XP2 pending 0x2d67680
bool GameCore::WorldBuilder::Mod::LocalizationPair::SetID(const char * pszID) {
    throw "TODO: reconstruct 0x2d67680";
}
// XP2 pending 0x2d46600
const String::BasicU8 & GameCore::WorldBuilder::Mod::LocalizationPair::GetString() const {
    throw "TODO: reconstruct 0x2d46600";
}
// XP2 pending 0x2d67690
bool GameCore::WorldBuilder::Mod::LocalizationPair::SetString(const char * pszString) {
    throw "TODO: reconstruct 0x2d67690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::LocalizationPairs
// XP2 pending 0x2d68290
GameCore::WorldBuilder::Mod::LocalizationPairs::LocalizationPairs() {
    throw "TODO: reconstruct 0x2d68290";
}
// XP2 pending 0x2d68400
GameCore::WorldBuilder::Mod::LocalizationPairs::~LocalizationPairs() {
    throw "TODO: reconstruct 0x2d68400";
}
// XP2 pending 0x2d68580
GameCore::WorldBuilder::Mod::LocalizationPairs::LocalizationPairs(GameCore::WorldBuilder::Mod::LocalizationPairs &&) {
    throw "TODO: reconstruct 0x2d68580";
}
// XP2 pending 0x2d676a0
bool GameCore::WorldBuilder::Mod::LocalizationPairs::Add(const char * pszID, const char * pszString) {
    throw "TODO: reconstruct 0x2d676a0";
}
// XP2 pending 0x2d67840
bool GameCore::WorldBuilder::Mod::LocalizationPairs::Remove(const char * pszID) {
    throw "TODO: reconstruct 0x2d67840";
}
// XP2 pending 0x2d677c0
bool GameCore::WorldBuilder::Mod::LocalizationPairs::SetByIndex(int iIndex, const char * pszID, const char * pszString) {
    throw "TODO: reconstruct 0x2d677c0";
}
// XP2 pending 0x2d465e0
const GameCore::WorldBuilder::Mod::LocalizationPairs::List & GameCore::WorldBuilder::Mod::LocalizationPairs::GetList() const {
    throw "TODO: reconstruct 0x2d465e0";
}
// XP2 pending 0x2d67870
void GameCore::WorldBuilder::Mod::LocalizationPairs::Clear() {
    throw "TODO: reconstruct 0x2d67870";
}
// XP2 pending 0x2d67880
const char * GameCore::WorldBuilder::Mod::LocalizationPairs::Find(const char * pszID) const {
    throw "TODO: reconstruct 0x2d67880";
}
// XP2 pending 0x2d67750
std::__1::list<GameCore::WorldBuilder::Mod::LocalizationPair, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationPair> >::iterator GameCore::WorldBuilder::Mod::LocalizationPairs::Find(const char * pszID) {
    throw "TODO: reconstruct 0x2d67750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::LocalizationStringTable
// XP2 pending 0x2d683a0
GameCore::WorldBuilder::Mod::LocalizationStringTable::~LocalizationStringTable() {
    throw "TODO: reconstruct 0x2d683a0";
}
// XP2 pending 0x2d67980
GameCore::WorldBuilder::Mod::LocalizationStringTable::LocalizationStringTable() {
    throw "TODO: reconstruct 0x2d67980";
}
// XP2 pending 0x2d679a0
bool GameCore::WorldBuilder::Mod::LocalizationStringTable::Add(const char * pszLocale, const char * pszID, const char * pszString) {
    throw "TODO: reconstruct 0x2d679a0";
}
// XP2 pending 0x2d67b00
bool GameCore::WorldBuilder::Mod::LocalizationStringTable::Remove(const char * pszLocale, const char * pszID) {
    throw "TODO: reconstruct 0x2d67b00";
}
// XP2 pending 0x2d67b50
void GameCore::WorldBuilder::Mod::LocalizationStringTable::Clear() {
    throw "TODO: reconstruct 0x2d67b50";
}
// XP2 pending 0x2d67b60
const char * GameCore::WorldBuilder::Mod::LocalizationStringTable::Find(const char * pszLocale, const char * pszID) const {
    throw "TODO: reconstruct 0x2d67b60";
}
// XP2 pending 0x2d67ba0
std::__1::list<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >::const_iterator GameCore::WorldBuilder::Mod::LocalizationStringTable::FindLocale(const char * pszLocale) const {
    throw "TODO: reconstruct 0x2d67ba0";
}
// XP2 pending 0x2d67c20
bool GameCore::WorldBuilder::Mod::LocalizationStringTable::SetByIndex(int iIndex, const char * pszLocale, const char * pszID, const char * pszString) {
    throw "TODO: reconstruct 0x2d67c20";
}
// XP2 pending 0x2d465b0
const GameCore::WorldBuilder::Mod::LocalizationStringTable::List & GameCore::WorldBuilder::Mod::LocalizationStringTable::GetLanguages() const {
    throw "TODO: reconstruct 0x2d465b0";
}
// XP2 pending 0x2d67a80
std::__1::list<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >::iterator GameCore::WorldBuilder::Mod::LocalizationStringTable::FindLocale(const char * pszLocale) {
    throw "TODO: reconstruct 0x2d67a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::Manager
// XP2 pending 0x2d67ca0
GameCore::WorldBuilder::Mod::Manager::Manager() {
    throw "TODO: reconstruct 0x2d67ca0";
}
// XP2 pending 0x2d67d00
GameCore::WorldBuilder::Mod::Manager::~Manager() {
    throw "TODO: reconstruct 0x2d67d00";
}
// XP2 pending 0x2d67d30
void GameCore::WorldBuilder::Mod::Manager::Initialize() {
    throw "TODO: reconstruct 0x2d67d30";
}
// XP2 pending 0x2d68140
void GameCore::WorldBuilder::Mod::Manager::Uninitialize() {
    throw "TODO: reconstruct 0x2d68140";
}
// XP2 pending 0x2d69ff0
const GameCore::WorldBuilder::Mod::MetaData & GameCore::WorldBuilder::Mod::Manager::GetMetaData() const {
    throw "TODO: reconstruct 0x2d69ff0";
}
// XP2 pending 0x2d68150
GameCore::WorldBuilder::Mod::MetaData & GameCore::WorldBuilder::Mod::Manager::EditMetaData() {
    throw "TODO: reconstruct 0x2d68150";
}
// XP2 pending 0x2d6a000
const GameCore::WorldBuilder::Mod::MapSettings & GameCore::WorldBuilder::Mod::Manager::GetMapSettings() const {
    throw "TODO: reconstruct 0x2d6a000";
}
// XP2 pending 0x2d68160
GameCore::WorldBuilder::Mod::MapSettings & GameCore::WorldBuilder::Mod::Manager::EditMapSettings() {
    throw "TODO: reconstruct 0x2d68160";
}
// XP2 pending 0x2d6a010
const GameCore::WorldBuilder::Mod::WorldBuilderSettings & GameCore::WorldBuilder::Mod::Manager::GetWorldBuilderSettings() const {
    throw "TODO: reconstruct 0x2d6a010";
}
// XP2 pending 0x2d68170
GameCore::WorldBuilder::Mod::WorldBuilderSettings & GameCore::WorldBuilder::Mod::Manager::EditWorldBuilderSettings() {
    throw "TODO: reconstruct 0x2d68170";
}
// XP2 pending 0x2d465a0
const GameCore::WorldBuilder::Mod::LocalizationStringTable & GameCore::WorldBuilder::Mod::Manager::GetLocalizationStrings() const {
    throw "TODO: reconstruct 0x2d465a0";
}
// XP2 pending 0x2d68180
GameCore::WorldBuilder::Mod::LocalizationStringTable & GameCore::WorldBuilder::Mod::Manager::EditLocalizationStrings() {
    throw "TODO: reconstruct 0x2d68180";
}
// XP2 pending 0x2d68190
GameCore::WorldBuilder::Mod::Manager & GameCore::WorldBuilder::Mod::Manager::GetInstance() {
    throw "TODO: reconstruct 0x2d68190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::MapSettings
// XP2 pending 0x2d68330
GameCore::WorldBuilder::Mod::MapSettings::~MapSettings() {
    throw "TODO: reconstruct 0x2d68330";
}
// XP2 pending 0x2d67590
GameCore::WorldBuilder::Mod::MapSettings::MapSettings() {
    throw "TODO: reconstruct 0x2d67590";
}
// XP2 pending 0x2d69b60
const String::BasicU8 & GameCore::WorldBuilder::Mod::MapSettings::GetID() const {
    throw "TODO: reconstruct 0x2d69b60";
}
// XP2 pending 0x2d675f0
void GameCore::WorldBuilder::Mod::MapSettings::SetID(const char * pszID) {
    throw "TODO: reconstruct 0x2d675f0";
}
// XP2 pending 0x2d69b40
const String::BasicU8 & GameCore::WorldBuilder::Mod::MapSettings::GetName() const {
    throw "TODO: reconstruct 0x2d69b40";
}
// XP2 pending 0x2d67600
void GameCore::WorldBuilder::Mod::MapSettings::SetName(const char * pszName) {
    throw "TODO: reconstruct 0x2d67600";
}
// XP2 pending 0x2d69b50
const String::BasicU8 & GameCore::WorldBuilder::Mod::MapSettings::GetDescription() const {
    throw "TODO: reconstruct 0x2d69b50";
}
// XP2 pending 0x2d67610
void GameCore::WorldBuilder::Mod::MapSettings::SetDescription(const char * pszDescription) {
    throw "TODO: reconstruct 0x2d67610";
}
// XP2 pending 0x2d67620
void GameCore::WorldBuilder::Mod::MapSettings::Clear() {
    throw "TODO: reconstruct 0x2d67620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::MetaData
// XP2 pending 0x2d68360
GameCore::WorldBuilder::Mod::MetaData::~MetaData() {
    throw "TODO: reconstruct 0x2d68360";
}
// XP2 pending 0x2d67390
GameCore::WorldBuilder::Mod::MetaData::MetaData() {
    throw "TODO: reconstruct 0x2d67390";
}
// XP2 pending 0x2d69ab0
Types::GUID GameCore::WorldBuilder::Mod::MetaData::GetID() const {
    throw "TODO: reconstruct 0x2d69ab0";
}
// XP2 pending 0x2d674c0
void GameCore::WorldBuilder::Mod::MetaData::SetID(const Types::GUID & kGUID) {
    throw "TODO: reconstruct 0x2d674c0";
}
// XP2 pending 0x2d69ac0
uint GameCore::WorldBuilder::Mod::MetaData::GetVersion() const {
    throw "TODO: reconstruct 0x2d69ac0";
}
// XP2 pending 0x2d67510
void GameCore::WorldBuilder::Mod::MetaData::SetVersion(uint uiVersion) {
    throw "TODO: reconstruct 0x2d67510";
}
// XP2 pending 0x2d69ae0
const String::BasicU8 & GameCore::WorldBuilder::Mod::MetaData::GetType() const {
    throw "TODO: reconstruct 0x2d69ae0";
}
// XP2 pending 0x2d67530
void GameCore::WorldBuilder::Mod::MetaData::SetType(const char * pszType) {
    throw "TODO: reconstruct 0x2d67530";
}
// XP2 pending 0x2d69ad0
const String::BasicU8 & GameCore::WorldBuilder::Mod::MetaData::GetTitle() const {
    throw "TODO: reconstruct 0x2d69ad0";
}
// XP2 pending 0x2d67540
void GameCore::WorldBuilder::Mod::MetaData::SetTitle(const char * pszTitle) {
    throw "TODO: reconstruct 0x2d67540";
}
// XP2 pending 0x2d69af0
const String::BasicU8 & GameCore::WorldBuilder::Mod::MetaData::GetTeaser() const {
    throw "TODO: reconstruct 0x2d69af0";
}
// XP2 pending 0x2d67550
void GameCore::WorldBuilder::Mod::MetaData::SetTeaser(const char * pszTeaser) {
    throw "TODO: reconstruct 0x2d67550";
}
// XP2 pending 0x2d69b00
const String::BasicU8 & GameCore::WorldBuilder::Mod::MetaData::GetDescription() const {
    throw "TODO: reconstruct 0x2d69b00";
}
// XP2 pending 0x2d67560
void GameCore::WorldBuilder::Mod::MetaData::SetDescription(const char * pszDescription) {
    throw "TODO: reconstruct 0x2d67560";
}
// XP2 pending 0x2d69b10
const String::BasicU8 & GameCore::WorldBuilder::Mod::MetaData::GetAuthors() const {
    throw "TODO: reconstruct 0x2d69b10";
}
// XP2 pending 0x2d67570
void GameCore::WorldBuilder::Mod::MetaData::SetAuthors(const char * pszAuthors) {
    throw "TODO: reconstruct 0x2d67570";
}
// XP2 pending 0x2d69b20
const String::BasicU8 & GameCore::WorldBuilder::Mod::MetaData::GetSpecialThanks() const {
    throw "TODO: reconstruct 0x2d69b20";
}
// XP2 pending 0x2d67580
void GameCore::WorldBuilder::Mod::MetaData::SetSpecialThanks(const char * pszSpecialThanks) {
    throw "TODO: reconstruct 0x2d67580";
}
// XP2 pending 0x2d67460
void GameCore::WorldBuilder::Mod::MetaData::Clear() {
    throw "TODO: reconstruct 0x2d67460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::WorldBuilderSettings
// XP2 pending 0x2d68320
GameCore::WorldBuilder::Mod::WorldBuilderSettings::~WorldBuilderSettings() {
    throw "TODO: reconstruct 0x2d68320";
}
// XP2 pending 0x2d67c70
GameCore::WorldBuilder::Mod::WorldBuilderSettings::WorldBuilderSettings() {
    throw "TODO: reconstruct 0x2d67c70";
}
// XP2 pending 0x2d69b30
const String::BasicU8 & GameCore::WorldBuilder::Mod::WorldBuilderSettings::GetID() const {
    throw "TODO: reconstruct 0x2d69b30";
}
// XP2 pending 0x2d67c90
void GameCore::WorldBuilder::Mod::WorldBuilderSettings::SetID(const char * pszID) {
    throw "TODO: reconstruct 0x2d67c90";
}
#endif // XP2 scaffold
