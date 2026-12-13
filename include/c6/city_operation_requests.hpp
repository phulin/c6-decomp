#pragma once

#include "c6/production.hpp"

#include <functional>
#include <iosfwd>
#include <string_view>

namespace c6 {

struct CachedTurn {
    const Processor& turns;
    std::int32_t owner;
    bool active = false;
    [[nodiscard]] bool IsTurnActive() const;
    [[nodiscard]] bool CanUnreadyTurn() const;

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Instance
public:
    // XP2 declaration 0x27e2300
    CachedTurn(GameCore::PlayerTypes eID);
    // No separate body
    CachedTurn(const GameCore::Cache::Player::Instance &);
    // No separate body
    CachedTurn(GameCore::Cache::Player::Instance &&);
    // XP2 declaration 0x27e23f0
    ~CachedTurn();
    // XP2 declaration 0x27e2430
    void Initialize(const GameCore::Player::Instance * pkPlayer, bool bInitializeChildObjects);
    // XP2 declaration 0x27e2a00
    void Uninitialize();
    // XP2 declaration 0x27e2b50
    void Update(const GameCore::Player::Instance * pkPlayer, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27e2f00
    void Update(const GameCore::Cache::Player::EventStream::PlayerEntry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27e2b40
    bool IsInitialized() const;
    // XP2 declaration 0x27063a0
    GameCore::PlayerTypes GetID() const;
    // XP2 declaration 0x279b930
    GameCore::Cache::Player::PlayerID GetComponentID() const;
    // XP2 declaration 0x279b5a0
    GameCore::TeamTypes GetTeam() const;
    // XP2 declaration 0x27796d0
    bool IsAlive() const;
    // XP2 declaration 0x2706370
    bool WasEverAlive() const;
    // XP2 declaration 0x278a410
    bool IsHuman() const;
    // XP2 declaration 0x279b980
    bool IsAI() const;
    // XP2 declaration 0x27e2f40
    bool IsBarbarian() const;
    // XP2 declaration 0x280edf0
    bool IsFreeCities() const;
    // XP2 declaration 0x278a400
    bool IsMajor() const;
    // XP2 declaration 0x279b970
    bool IsMinor() const;
    // XP2 declaration 0x27e3220
    bool IsTurnActiveComplete() const;
    // XP2 declaration 0x2c8d250
    bool NeedsTurnActiveUpdate() const;
    // XP2 declaration 0x2c8d240
    bool IsSimultaneousTurns() const;
    // XP2 declaration 0x279b950
    int GetScore() const;
    // XP2 declaration 0x27e2fe0
    int GetCategoryScore(int eCategory) const;
    // XP2 declaration 0x27e3040
    GameCore::FixedPoint GetCivilianLoyalty() const;
    // XP2 declaration 0x27e30a0
    int GetFavor() const;
    // XP2 declaration 0x27e30d0
    GameCore::FixedPoint GetFavorPerTurn() const;
    // XP2 declaration 0x27e3150
    std::__1::string GetFavorPerTurnToolTip() const;
    // XP2 declaration 0x27e31f0
    int GetFavorEnteringCongress() const;
    // XP2 declaration 0x279b960
    GameCore::EraTypes GetEra() const;
    // XP2 declaration 0x2c8d230
    GameCore::CivilizationTypes GetCivilization() const;
    // XP2 declaration 0x27e2f80
    GameCore::FixedPoint GetYieldRate(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x27e32a0
    const GameCore::Cache::Player::Cities & GetCities() const;
    // XP2 declaration 0x27e32b0
    const GameCore::Cache::Player::Districts & GetDistricts() const;
    // XP2 declaration 0x27e32c0
    const GameCore::Cache::Player::Techs & GetTechs() const;
    // XP2 declaration 0x27e32d0
    const GameCore::Cache::Player::Resources & GetResources() const;
    // XP2 declaration 0x27e32e0
    const GameCore::Cache::Player::Culture & GetCulture() const;
    // XP2 declaration 0x27e32f0
    const GameCore::Cache::Player::Diplomacy & GetDiplomacy() const;
    // XP2 declaration 0x27e3300
    const GameCore::Cache::AI::Diplomatic & GetDiplomaticAI() const;
    // XP2 declaration 0x27e3310
    const GameCore::Cache::AI::GrandStrategic & GetGrandStrategicAI() const;
    // XP2 declaration 0x27e3320
    const GameCore::Cache::Player::Religion & GetReligion() const;
    // XP2 declaration 0x27e3330
    const GameCore::Cache::Player::Trade & GetTrade() const;
    // XP2 declaration 0x27e3340
    const GameCore::Cache::Player::Treasury & GetTreasury() const;
    // XP2 declaration 0x27e3350
    const GameCore::Cache::Player::Units & GetUnits() const;
    // XP2 declaration 0x27e3360
    const GameCore::Cache::Player::WMDs & GetWMDs() const;
    // XP2 declaration 0x27e3370
    const GameCore::Cache::Player::Improvements & GetImprovements() const;
    // XP2 declaration 0x27e3380
    const GameCore::Cache::Player::Stats & GetStats() const;
    // XP2 declaration 0x27e3390
    const GameCore::Cache::Player::GreatPeoplePoints & GetGreatPeoplePoints() const;
    // XP2 declaration 0x27e33a0
    const GameCore::Cache::Player::Influence & GetInfluence() const;
    // XP2 declaration 0x27e33b0
    const GameCore::Cache::AI::InfluenceMap & GetInfluenceMap() const;
    // XP2 declaration 0x27e33c0
    const GameCore::Cache::Player::Governors & GetGovernors() const;
    // XP2 declaration 0x27e28d0
    GameCore::Cache::Player::Cities & EditCities();
    // XP2 declaration 0x27e28e0
    GameCore::Cache::Player::Districts & EditDistricts();
    // XP2 declaration 0x27e2900
    GameCore::Cache::Player::Techs & EditTechs();
    // XP2 declaration 0x27e2960
    GameCore::Cache::Player::Resources & EditResources();
    // XP2 declaration 0x27e2910
    GameCore::Cache::Player::Culture & EditCulture();
    // XP2 declaration 0x27e2920
    GameCore::Cache::Player::Diplomacy & EditDiplomacy();
    // XP2 declaration 0x27e2930
    GameCore::Cache::AI::Diplomatic & EditDiplomaticAI();
    // XP2 declaration 0x27e2940
    GameCore::Cache::AI::GrandStrategic & EditGrandStrategicAI();
    // XP2 declaration 0x27e2950
    GameCore::Cache::Player::Religion & EditReligion();
    // XP2 declaration 0x27e2970
    GameCore::Cache::Player::Trade & EditTrade();
    // XP2 declaration 0x27e2980
    GameCore::Cache::Player::Treasury & EditTreasury();
    // XP2 declaration 0x27e28f0
    GameCore::Cache::Player::Units & EditUnits();
    // XP2 declaration 0x27e2990
    GameCore::Cache::Player::WMDs & EditWMDs();
    // XP2 declaration 0x27e29a0
    GameCore::Cache::Player::Improvements & EditImprovements();
    // XP2 declaration 0x27e29b0
    GameCore::Cache::Player::Stats & EditStats();
    // XP2 declaration 0x27e29c0
    GameCore::Cache::Player::GreatPeoplePoints & EditGreatPeoplePoints();
    // XP2 declaration 0x27e29d0
    GameCore::Cache::Player::Influence & EditInfluence();
    // XP2 declaration 0x27e29e0
    GameCore::Cache::AI::InfluenceMap & EditInfluenceMap();
    // XP2 declaration 0x27e29f0
    GameCore::Cache::Player::Governors & EditGovernors();
    // No separate body
    Data::TypedVariantMap & EditProperties();
    // XP2 declaration 0x279e630
    const Data::TypedVariantMap & GetProperties() const;
    // XP2 declaration 0x279e580
    const Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1, 0> > & GetAgendas() const;
    // XP2 declaration 0x28134a0
    const Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1, 0> > & GetAgendaVisibilities() const;
    // XP2 declaration 0x27e2750
    static void Fill(const GameCore::Player::Instance * pkPlayer, GameCore::Player::Reflection::Constants1 * pkData);
    // XP2 declaration 0x27e2790
    static void Fill(const GameCore::Player::Instance * pkPlayer, GameCore::Player::Reflection::Variants1 * pkData, bool bOnlyChanged);
#endif // XP2 scaffold
};

namespace city_operations {
using Id = std::int32_t;
using Hash = std::uint32_t;

struct Cache;
struct Message {
    Hash type;
    std::string_view name;
    Id owner = -1;
    Hash city = UINT32_MAX;
    std::int16_t component_type = 0;
    BuildRequest request{};

    Message();
    Message(Id, Hash, const BuildRequest&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<Message> CreateMessage();
    void Init(Id, Hash, const BuildRequest&);
    [[nodiscard]] bool GetUnreadiesTurn() const;
    void Execute(const Cache&) const;

#if 0 // XP2 scaffold
// GameCore::Messages::CityOperation
public:
    // XP2 declaration 0x271c970
    // XP2 declaration 0x2d21880
    virtual ~Message();  // virtual slot 0
protected:
    // XP2 declaration 0x2d217b0
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;  // virtual slot 7
#endif // XP2 scaffold
};

template<ProductionKind Kind>
struct Types {
    std::span<const Hash> rows{};
    [[nodiscard]] Hash IndexToHash(Id) const;
    [[nodiscard]] Id HashToIndex(Hash) const;
    void WriteIndexToHash(std::ostream&, Id) const;
    void Write(std::ostream&, Id) const;
    [[nodiscard]] Id Read(std::istream&) const;
};

template<> Hash Types<ProductionKind::unit>::IndexToHash(Id) const;
template<> Id Types<ProductionKind::unit>::HashToIndex(Hash) const;
template<> void Types<ProductionKind::unit>::WriteIndexToHash(std::ostream&, Id) const;
template<> void Types<ProductionKind::unit>::Write(std::ostream&, Id) const;
template<> Id Types<ProductionKind::unit>::Read(std::istream&) const;

template<> Hash Types<ProductionKind::building>::IndexToHash(Id) const;
template<> Id Types<ProductionKind::building>::HashToIndex(Hash) const;
template<> void Types<ProductionKind::building>::WriteIndexToHash(std::ostream&, Id) const;
template<> void Types<ProductionKind::building>::Write(std::ostream&, Id) const;
template<> Id Types<ProductionKind::building>::Read(std::istream&) const;

template<> Hash Types<ProductionKind::district>::IndexToHash(Id) const;
template<> Id Types<ProductionKind::district>::HashToIndex(Hash) const;
template<> void Types<ProductionKind::district>::WriteIndexToHash(std::ostream&, Id) const;
template<> void Types<ProductionKind::district>::Write(std::ostream&, Id) const;
template<> Id Types<ProductionKind::district>::Read(std::istream&) const;

template<> Hash Types<ProductionKind::project>::IndexToHash(Id) const;
template<> Id Types<ProductionKind::project>::HashToIndex(Hash) const;
template<> void Types<ProductionKind::project>::WriteIndexToHash(std::ostream&, Id) const;
template<> void Types<ProductionKind::project>::Write(std::ostream&, Id) const;
template<> Id Types<ProductionKind::project>::Read(std::istream&) const;

struct Codec {
    const CityOperationManager& manager;
    const Map& map;
    Types<ProductionKind::building> buildings{};
    Types<ProductionKind::unit> units{};
    Types<ProductionKind::district> districts{};
    Types<ProductionKind::project> projects{};

    static void WriteOperation(std::ostream&, Id);
    static Id ReadOperation(std::istream&);
    static void WriteFormation(std::ostream&, Id);
    static Id ReadFormation(std::istream&);
    static void WriteMode(std::ostream&, BuildInsertMode);
    static BuildInsertMode ReadMode(std::istream&);
    void WriteParameters(std::ostream&, const BuildParameters&) const;
    void ReadParameters(std::istream&, BuildParameters&) const;
    void WriteRequest(std::ostream&, const BuildRequest&) const;
    void ReadRequest(std::istream&, BuildRequest&) const;
    void PutInBufferBody(std::ostream&, const Message&) const;
    void SetFromBufferBody(std::istream&, Message&) const;
    void WriteBuild(std::ostream&, const BuildOperation&) const;
    void ReadBuild(std::istream&, BuildOperation&) const;
};

// The city manager is bound to one owner. Sending uses the shared definition
// tables even if the requested city is no longer present.
struct Cache {
    CityOperationManager& manager;
    const Map& map;
    const CityBuildQueue& definitions;
    CachedTurn player{manager.Turns(), manager.owner};
    std::function<CityBuildQueue*(Hash)> find{};
    std::function<void(const Message&)> broadcast{};
    std::function<void(Id)> update_blocking{};
    std::function<void(bool)> lock{};

    [[nodiscard]] bool CanStartOperation(Id, Hash city, Hash operation, const BuildFields&,
                                         bool preview, ProductionDiagnostics* = nullptr) const;
    void RequestOperation(Id, Hash city, Hash operation, const BuildFields&) const;
    [[nodiscard]] bool bound(Id id) const;
    void send(Hash city, Hash operation, const BuildFields&) const;
};

struct CityOperations {
    const Cache& cache;
    [[nodiscard]] bool CanStart(Id, Hash city, Hash operation, const BuildFields&,
                                bool preview, ProductionDiagnostics* = nullptr) const;
    void Request(Id, Hash city, Hash operation, const BuildFields&) const;

#if 0 // XP2 scaffold
// GameCore::Exports::CityOperations
public:
    // XP2 declaration 0x2c7be80
    CityOperations();
    // XP2 declaration 0x2c7bea0
    ~CityOperations();
    // XP2 declaration 0x2c7beb0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
protected:
    // XP2 declaration 0x2c7bf10
    virtual void Destroy();  // virtual slot 1
    // XP2 declaration 0x2c7c140
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7c150
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c7be60
    static void operator delete(void * p);
    // XP2 declaration 0x2c7be70
    static void * operator new(size_t bytes);
#endif // XP2 scaffold
};

void RequestCityOperation(const Cache&, Id, Hash city, Hash operation, const BuildFields&);

} // namespace city_operations
} // namespace c6
