#pragma once

#include "XP2/Types.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Player/Reflection/Constants1.hpp"
#include "GameCore/Player/Reflection/Variants1.hpp"

#include <functional>
#include <iosfwd>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace Simulation { struct ProductionDiagnostics; }
namespace GameCore::Cache::Player {

struct Instance {
    explicit Instance(GameCore::PlayerTypes id);
    ~Instance();
    Instance(const Instance&) = delete;
    Instance& operator=(const Instance&) = delete;

    Instance(const GameCore::Phase::Processor& processor, std::int32_t owner, bool active = false);
    void SetTurnActive(bool active);
    std::int32_t Owner() const;
    [[nodiscard]] bool IsTurnActive() const;
    [[nodiscard]] bool CanUnreadyTurn() const;

public:
    bool WasEverAlive() const;
    GameCore::PlayerTypes GetID() const;
    bool IsAlive() const;
    bool IsMajor() const;
    bool IsHuman() const;
    GameCore::TeamTypes GetTeam() const;
    GameCore::Cache::Player::PlayerID GetComponentID() const;
    int GetScore() const;
    GameCore::EraTypes GetEra() const;
    bool IsMinor() const;
    bool IsAI() const;
    // DWARF: const Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1, 0> > & GetAgendas() const;
    const ::Types::Vector<GameCore::AgendaTypes, ::Types::LinearAlloc::Default<1, 0>>& GetAgendas() const;
    // DWARF: const Data::TypedVariantMap & GetProperties() const;
    const ::Data::TypedVariantMap & GetProperties() const;
    // XP2 declaration 0x27e2430
    void Initialize(const GameCore::Player::Instance * pkPlayer, bool bInitializeChildObjects);
    // XP2 declaration 0x27e2750
    static void Fill(const GameCore::Player::Instance * pkPlayer, GameCore::Player::Reflection::Constants1 * pkData);
    // XP2 declaration 0x27e2790
    static void Fill(const GameCore::Player::Instance * pkPlayer, GameCore::Player::Reflection::Variants1 * pkData, bool bOnlyChanged);
    GameCore::Cache::Player::Cities & EditCities();
    GameCore::Cache::Player::Districts & EditDistricts();
    GameCore::Cache::Player::Units & EditUnits();
    GameCore::Cache::Player::Techs & EditTechs();
    GameCore::Cache::Player::Culture & EditCulture();
    GameCore::Cache::Player::Diplomacy & EditDiplomacy();
    GameCore::Cache::AI::Diplomatic & EditDiplomaticAI();
    GameCore::Cache::AI::GrandStrategic & EditGrandStrategicAI();
    GameCore::Cache::Player::Religion & EditReligion();
    GameCore::Cache::Player::Resources & EditResources();
    GameCore::Cache::Player::Trade & EditTrade();
    GameCore::Cache::Player::Treasury & EditTreasury();
    GameCore::Cache::Player::WMDs & EditWMDs();
    GameCore::Cache::Player::Improvements & EditImprovements();
    GameCore::Cache::Player::Stats & EditStats();
    GameCore::Cache::Player::GreatPeoplePoints & EditGreatPeoplePoints();
    GameCore::Cache::Player::Influence & EditInfluence();
    GameCore::Cache::AI::InfluenceMap & EditInfluenceMap();
    GameCore::Cache::Player::Governors & EditGovernors();
    void Uninitialize();
    bool IsInitialized() const;
    // XP2 declaration 0x27e2b50
    void Update(const GameCore::Player::Instance * pkPlayer, bool bUpdateChildObjects, bool bSyncCheck);
    void Update(const GameCore::Cache::Player::EventStream::PlayerEntry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27e2f40
    bool IsBarbarian() const;
    // XP2 declaration 0x27e2f80
    GameCore::FixedPoint GetYieldRate(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x27e2fe0
    int GetCategoryScore(int eCategory) const;
    // XP2 declaration 0x27e3040
    GameCore::FixedPoint GetCivilianLoyalty() const;
    // XP2 declaration 0x27e30a0
    int GetFavor() const;
    // XP2 declaration 0x27e30d0
    GameCore::FixedPoint GetFavorPerTurn() const;
    // XP2 declaration 0x27e3150
    // DWARF: std::__1::string GetFavorPerTurnToolTip() const;
    std::string GetFavorPerTurnToolTip() const;
    // XP2 declaration 0x27e31f0
    int GetFavorEnteringCongress() const;
    // XP2 declaration 0x27e3220
    bool IsTurnActiveComplete() const;
    const GameCore::Cache::Player::Cities & GetCities() const;
    const GameCore::Cache::Player::Districts & GetDistricts() const;
    const GameCore::Cache::Player::Techs & GetTechs() const;
    const GameCore::Cache::Player::Resources & GetResources() const;
    const GameCore::Cache::Player::Culture & GetCulture() const;
    const GameCore::Cache::Player::Diplomacy & GetDiplomacy() const;
    const GameCore::Cache::AI::Diplomatic & GetDiplomaticAI() const;
    const GameCore::Cache::AI::GrandStrategic & GetGrandStrategicAI() const;
    const GameCore::Cache::Player::Religion & GetReligion() const;
    const GameCore::Cache::Player::Trade & GetTrade() const;
    const GameCore::Cache::Player::Treasury & GetTreasury() const;
    const GameCore::Cache::Player::Units & GetUnits() const;
    const GameCore::Cache::Player::WMDs & GetWMDs() const;
    const GameCore::Cache::Player::Improvements & GetImprovements() const;
    const GameCore::Cache::Player::Stats & GetStats() const;
    const GameCore::Cache::Player::GreatPeoplePoints & GetGreatPeoplePoints() const;
    const GameCore::Cache::Player::Influence & GetInfluence() const;
    const GameCore::Cache::AI::InfluenceMap & GetInfluenceMap() const;
    const GameCore::Cache::Player::Governors & GetGovernors() const;
    bool IsFreeCities() const;
    // DWARF: const Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1, 0> > & GetAgendaVisibilities() const;
    const ::Types::Vector<GameCore::DiplomaticVisibilityTypes, ::Types::LinearAlloc::Default<1, 0>>& GetAgendaVisibilities() const;
    GameCore::CivilizationTypes GetCivilization() const;
    bool IsSimultaneousTurns() const;
    bool NeedsTurnActiveUpdate() const;

private:
    GameCore::Player::Reflection::Constants1 m_kConstant;
    GameCore::Player::Reflection::Variants1 m_kVariant;
    ::Data::TypedVariantMap m_kProperties;
    GameCore::Cache::Player::InstanceValues* m_pkValues;
    const GameCore::Phase::Processor* turns = nullptr;
};

} // namespace GameCore::Cache::Player

namespace Simulation {

namespace CityOperations {
using Id = std::int32_t;
using Hash = std::uint32_t;

struct Cache;
}
}

namespace GameCore::Messages {

struct CityOperation {
    Simulation::CityOperations::Hash type;
    std::string_view name;
    Simulation::CityOperations::Id owner = -1;
    Simulation::CityOperations::Hash city = UINT32_MAX;
    std::int16_t component_type = 0;
    Simulation::BuildRequest request{};

    CityOperation();
    CityOperation(Simulation::CityOperations::Id, Simulation::CityOperations::Hash, const Simulation::BuildRequest&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<CityOperation> CreateMessage();
    void Init(Simulation::CityOperations::Id, Simulation::CityOperations::Hash, const Simulation::BuildRequest&);
    [[nodiscard]] bool GetUnreadiesTurn() const;
    void Execute(const Simulation::CityOperations::Cache&) const;

public:
    // XP2 declaration 0x271c970
    // XP2 declaration 0x2d21880
    void Destruct();
    // XP2 declaration 0x2d217b0
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages

namespace Simulation {

namespace CityOperations {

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
    const GameCore::City::Operations::Manager& manager;
    const GameCore::Map::IInstance& map;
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
    void PutInBufferBody(std::ostream&, const GameCore::Messages::CityOperation&) const;
    void SetFromBufferBody(std::istream&, GameCore::Messages::CityOperation&) const;
    void WriteBuild(std::ostream&, const GameCore::City::Operations::Operation&) const;
    void ReadBuild(std::istream&, GameCore::City::Operations::Operation&) const;
};

// The city manager is bound to one owner. Sending uses the shared definition
// tables even if the requested city is no longer present.
struct Cache {
    GameCore::City::Operations::Manager& manager;
    const GameCore::Map::IInstance& map;
    const GameCore::City::BuildQueue& definitions;
    GameCore::Cache::Player::Instance player{manager.Turns(), manager.owner};
    std::function<GameCore::City::BuildQueue*(Hash)> find{};
    std::function<void(const GameCore::Messages::CityOperation&)> broadcast{};
    std::function<void(Id)> update_blocking{};
    std::function<void(bool)> lock{};

    [[nodiscard]] bool CanStartOperation(Id, Hash city, Hash operation, const Data::TypedVariantMap&,
                                         bool preview, ProductionDiagnostics* = nullptr) const;
    void RequestOperation(Id, Hash city, Hash operation, const Data::TypedVariantMap&) const;
    [[nodiscard]] bool bound(Id id) const;
    void send(Hash city, Hash operation, const Data::TypedVariantMap&) const;
};

}
}

namespace GameCore::Exports {

struct CityOperations {
    const Simulation::CityOperations::Cache& cache;
    [[nodiscard]] bool CanStart(Simulation::CityOperations::Id, Simulation::CityOperations::Hash city, Simulation::CityOperations::Hash operation, const Data::TypedVariantMap&,
                                bool preview, Simulation::ProductionDiagnostics* = nullptr) const;
    void Request(Simulation::CityOperations::Id, Simulation::CityOperations::Hash city, Simulation::CityOperations::Hash operation, const Data::TypedVariantMap&) const;

public:
    // XP2 declaration 0x2c7be60
    static void Deallocate(void * p);
    // XP2 declaration 0x2c7be70
    static void* Allocate(size_t bytes);
    // XP2 declaration 0x2c7be80
    static void Construct();
    // XP2 declaration 0x2c7bea0
    void Destruct();
    // XP2 declaration 0x2c7beb0
    void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c7bf10
    void Destroy();
    // XP2 declaration 0x2c7c140
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7c150
    unsigned int DecrementReference();
};

} // namespace GameCore::Exports

namespace Simulation {

namespace CityOperations {

void RequestCityOperation(const Cache&, Id, Hash city, Hash operation, const Data::TypedVariantMap&);

} // namespace CityOperations
} // namespace Simulation
