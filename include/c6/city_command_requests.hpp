#pragma once

#include "c6/blocking.hpp"
#include "c6/city_commands.hpp"

#include <iosfwd>

namespace c6::initialization { struct StartingGrants; }

namespace c6::city_command_requests {
using Hash = CityCommand::Hash;
using Id = std::int32_t;
using Target = NotificationTarget;
using Arguments = std::map<Hash, Hash>;

namespace key {
inline constexpr Hash flags = 0xc65a8ea6, modifiers = 0x97b20a17, directive = 0x7d835547,
    x = 0x53777b05, y = 0x4a6c4a44, yield = 0x2b8aba02, enabled = 0xd6fcf3e4,
    citizen = 0x3e129982, plot = 0xd17440ae, swap = 0xe40e23e4, building = 0xb5361112,
    unit = 0x8ec26d13, district = 0x5fae19ef, formation = 0x7ec3eadf;
}

// Ordered type hashes and the live unit collection. Find accepts indices too.
struct Definitions {
    const initialization::StartingGrants& grants;
    std::span<const Hash> buildings{}, districts{};
    [[nodiscard]] Id FindBuilding(Hash) const;
    [[nodiscard]] Id FindDistrict(Hash) const;

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>
public:
    // XP2 declaration 0x22465b0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> &&);
    // XP2 declaration 0x2249cb0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229e760
    void clear();
    // XP2 declaration 0x22b09b0
    void reserve(uint32_t count);
    // XP2 declaration 0x22b09f0
    void push_back(GameCore::Definition::Building * value);
    // XP2 declaration 0x22845c0
    c6::city_command_requests::Definitions::iterator begin();
    // XP2 declaration 0x1fe2970
    c6::city_command_requests::Definitions::const_iterator begin() const;
    // No separate body
    c6::city_command_requests::Definitions::const_iterator cbegin() const;
    // XP2 declaration 0x22845d0
    c6::city_command_requests::Definitions::iterator end();
    // XP2 declaration 0x1fe2980
    c6::city_command_requests::Definitions::const_iterator end() const;
    // No separate body
    c6::city_command_requests::Definitions::const_iterator cend() const;
    // XP2 declaration 0x1fe4ad0  stock catalog-lookup
    const GameCore::Definition::Building * At(uint32_t index) const;
    // XP2 declaration 0x2112720
    const GameCore::Definition::Building * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2907100  stock catalog-lookup
    const GameCore::Definition::Building * Find(const char * t) const;
    // XP2 declaration 0x28e1390  stock catalog-lookup
    int32_t FindIndex(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x2907730
    int32_t FindIndex(const char * t) const;
    // XP2 declaration 0x1fe8280  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x1fe2260  stock catalog-lookup
    uint32_t GetCount() const;
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>
public:
    // XP2 declaration 0x22468f0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> &&);
    // XP2 declaration 0x2249630
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229fe20
    void clear();
    // XP2 declaration 0x22c2b30
    void reserve(uint32_t count);
    // XP2 declaration 0x22c2b70
    void push_back(GameCore::Definition::District * value);
    // XP2 declaration 0x228d1f0
    c6::city_command_requests::Definitions::iterator begin();
    // XP2 declaration 0x1fe24d0
    c6::city_command_requests::Definitions::const_iterator begin() const;
    // No separate body
    c6::city_command_requests::Definitions::const_iterator cbegin() const;
    // XP2 declaration 0x228d200
    c6::city_command_requests::Definitions::iterator end();
    // XP2 declaration 0x1fe24e0
    c6::city_command_requests::Definitions::const_iterator end() const;
    // No separate body
    c6::city_command_requests::Definitions::const_iterator cend() const;
    // XP2 declaration 0x1fe2b00  stock catalog-lookup
    const GameCore::Definition::District * At(uint32_t index) const;
    // XP2 declaration 0x2112780
    const GameCore::Definition::District * AtRow(int32_t rowid) const;
    // XP2 declaration 0x29070e0  stock catalog-lookup
    const GameCore::Definition::District * Find(const char * t) const;
    // XP2 declaration 0x29ef780
    int32_t FindIndex(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x29ebbb0
    int32_t FindIndex(const char * t) const;
    // XP2 declaration 0x1fe8270  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x1fe2250  stock catalog-lookup
    uint32_t GetCount() const;
#endif // XP2 scaffold
};

struct Inputs {
    const Arguments& args;
    const Definitions& definitions;
};

struct Parameters {
    Hash modifiers = 0;
    virtual ~Parameters() = default;
    virtual bool Read(const Inputs&) = 0;
    virtual bool Write(std::ostream&) const = 0;
    virtual bool Read(std::istream&) = 0;
    [[nodiscard]] virtual CityCommand::Payload Decode(const Map*) const = 0;
};

struct RangeAttack final : Parameters {
    PlotCoord location;
    RangeAttack();
    static std::shared_ptr<Parameters> MakeParameters();
    bool Read(const Inputs&) override;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    CityCommand::Payload Decode(const Map*) const override { return location; }

#if 0 // XP2 scaffold
// GameCore::City::Commands::RangeAttack::ClassParameters
public:
    // XP2 declaration 0x281e7c0
    virtual ~RangeAttack();  // virtual slot 0
    // XP2 declaration 0x281ded0
    virtual AutoVariableString toString() const;  // virtual slot 6
#endif // XP2 scaffold
};

struct SetFocus final : Parameters {
    CityCommand::Focus focus;
    SetFocus();
    static std::shared_ptr<Parameters> MakeParameters();
    bool Read(const Inputs&) override;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    CityCommand::Payload Decode(const Map*) const override { return focus; }

#if 0 // XP2 scaffold
// GameCore::City::Commands::SetFocus::ClassParameters
public:
    // XP2 declaration 0x28199c0
    virtual ~SetFocus();  // virtual slot 0
    // XP2 declaration 0x2819660
    virtual AutoVariableString toString() const;  // virtual slot 6
#endif // XP2 scaffold
};

struct ManageCitizen final : Parameters {
    CityCommand::Location location;
    ManageCitizen();
    static std::shared_ptr<Parameters> MakeParameters();
    bool Read(const Inputs&) override;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    CityCommand::Payload Decode(const Map*) const override { return location; }

#if 0 // XP2 scaffold
// GameCore::City::Commands::ManageCitizen::ClassParameters
public:
    // XP2 declaration 0x281acc0
    virtual ~ManageCitizen();  // virtual slot 0
    // XP2 declaration 0x281a930
    virtual AutoVariableString toString() const;  // virtual slot 6
#endif // XP2 scaffold
};

struct SwapTileOwner final : Parameters {
    CityCommand::Location location;
    SwapTileOwner();
    static std::shared_ptr<Parameters> MakeParameters();
    bool Read(const Inputs&) override;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    CityCommand::Payload Decode(const Map*) const override { return location; }

#if 0 // XP2 scaffold
// GameCore::City::Commands::SwapTileOwner::ClassParameters
public:
    // XP2 declaration 0x281f0b0
    virtual ~SwapTileOwner();  // virtual slot 0
    // XP2 declaration 0x281ec20
    virtual AutoVariableString toString() const;  // virtual slot 6
#endif // XP2 scaffold
};

struct Destroy final : Parameters {
    Id directive;
    Destroy();
    static std::shared_ptr<Parameters> MakeParameters();
    bool Read(const Inputs&) override;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    CityCommand::Payload Decode(const Map*) const override { return directive; }

#if 0 // XP2 scaffold
// GameCore::City::Commands::Destroy::ClassParameters
public:
    // XP2 declaration 0x281a530
    virtual ~Destroy();  // virtual slot 0
    // XP2 declaration 0x2819c60
    virtual AutoVariableString toString() const;  // virtual slot 6
#endif // XP2 scaffold
};

// XP2 inherits XP1's purchase parameters. Keep the coordinates until dispatch.
struct Purchase final : Parameters {
    PlotCoord location;
    Id kind, index, formation;
    PurchaseYield yield;
    Purchase();
    static std::shared_ptr<Parameters> MakeParameters();
    bool Read(const Inputs&) override;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    CityCommand::Payload Decode(const Map*) const override;

#if 0 // XP2 scaffold
// GameCore::City::Commands::Purchase::ClassParameters
public:
    // XP2 declaration 0x281dc60
    virtual ~Purchase();  // virtual slot 0
    // XP2 declaration 0x281ca20
    virtual bool Read(Serialization::IStream & loadFrom);  // virtual slot 2
    // XP2 declaration 0x281c990
    virtual bool Write(Serialization::OStream & saveTo) const;  // virtual slot 3
    // XP2 declaration 0x281cab0
    virtual bool Read(const Data::TypedVariantMap & kParameters);  // virtual slot 4
    // XP2 declaration 0x281cbd0
    virtual AutoVariableString toString() const;  // virtual slot 6
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::XP1::Purchase::ClassParameters
public:
    // XP2 declaration 0x28214b0
    Purchase();
    // XP2 declaration 0x2821560
    virtual ~Purchase();  // virtual slot 0
    // XP2 declaration 0x28209d0
    virtual AutoVariableString toString() const;  // virtual slot 6
#endif // XP2 scaffold
};

struct Command {
    Id type;
    std::shared_ptr<Parameters> parameters;
    Id flags;
    Command();
    Command(const Command&) = default;
    // Linux XP2 RVA 0x2d21460
    Command& operator=(const Command&) = default;
    [[nodiscard]] CityCommand Decode(const Map*) const;

#if 0 // XP2 scaffold
// GameCore::City::Commands::Command
public:
    // XP2 declaration 0x1fe4bf0
    ~Command();
    // No separate body
    Command(GameCore::CityCommandTypes);
#endif // XP2 scaffold
};

struct Request : Command {
    bool from_user;
    Request();
    Request(const Request&) = default;
    // Linux XP2 RVA 0x2d21380
    Request& operator=(const Request&) = default;
    void Write(std::ostream&) const;
    void Read(std::istream&, const CityCommandRegistry&);

#if 0 // XP2 scaffold
// GameCore::City::Commands::Request
public:
    // No separate body
    Request(GameCore::CityCommandTypes);
#endif // XP2 scaffold
};

struct World {
    city_transfer::World& transfers;
    const CityCommandRegistry& handlers = CityCommandRegistry::XP2();
    std::function<std::optional<Hash>(WorkerCityID district)> district_city{};
    std::function<CityCommandContext(found_city::Record&)> context{};
    std::function<const CityPurchase*(found_city::Record&)> purchase{};

    [[nodiscard]] std::optional<CityCommandContext> Resolve(Target) const;
    [[nodiscard]] CityCommandManager Manager(const CityCommandContext&) const;
};

struct Message {
    static constexpr Hash type = 0x346b0a13;
    Target target;
    Request request;
    Message();
    Message(Target, const Request&);
    static std::unique_ptr<Message> CreateMessage();
    // Linux XP2 RVA 0x2d21440
    bool GetUnreadiesTurn() const { return true; }
    void Init(Target, const Request&);
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&, const CityCommandRegistry&);
    void Execute(const World&) const;

#if 0 // XP2 scaffold
// GameCore::Messages::CityCommand
public:
    // XP2 declaration 0x271c9a0
    // XP2 declaration 0x2d213b0
    virtual ~Message();  // virtual slot 0
    // XP2 declaration 0x2d21350
    static const char * GetInstanceName();
protected:
    // XP2 declaration 0x2d21290
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;  // virtual slot 7
#endif // XP2 scaffold
};

struct Cache {
    const World& world;
    Definitions definitions;
    std::function<bool(Id)> turn_active;
    std::function<void(const Message&)> broadcast;
    [[nodiscard]] bool CanStartCommand(Target, Hash, const Arguments&, bool preview = false,
        CityCommandResults* = nullptr) const;
    void RequestCommand(Target, Hash, const Arguments&) const;
};

struct CityCommands {
    const Cache& cache;
    [[nodiscard]] bool CanStart(Target, Hash, const Arguments&, bool preview = false,
        CityCommandResults* = nullptr) const;
    void Request(Target, Hash, const Arguments&) const;

#if 0 // XP2 scaffold
// GameCore::Exports::CityCommands
public:
    // XP2 declaration 0x2c7b270
    CityCommands();
    // XP2 declaration 0x2c7b290
    ~CityCommands();
    // XP2 declaration 0x2c7b2a0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
protected:
    // XP2 declaration 0x2c7b300
    virtual void Destroy();  // virtual slot 1
    // XP2 declaration 0x2c7b590
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7b5a0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c7b250
    static void operator delete(void * p);
    // XP2 declaration 0x2c7b260
    static void * operator new(size_t bytes);
#endif // XP2 scaffold
};

} // namespace c6::city_command_requests

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Cache::City::Manager
namespace GameCore::Cache::City {
class Manager {
public:
    // XP2 declaration 0x271c100
    static const GameCore::Cache::City::Instance * GetCity(const GameCore::Player::ComponentID & kCityID);
    // XP2 declaration 0x271c170
    static const GameCore::Cache::City::Instance * GetCityAt(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x271c1f0
    static const GameCore::Cache::District::Instance * GetDistrict(const GameCore::Player::ComponentID & kDistrictID);
    // XP2 declaration 0x271c260
    static const GameCore::Cache::District::Instance * GetDistrictAt(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x271c2e0
    static const GameCore::Cache::District::Instance * GetDistrictAt(uint uiPlotIndex);
    // XP2 declaration 0x271c370
    static const GameCore::Cache::Map::Plot::CityAttributes & GetAttributes(const GameCore::Cache::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x271c390
    static const GameCore::Cache::Map::Plot::CityAttributes & GetAttributes(int iPlotIndex);
    // XP2 declaration 0x271c3c0
    static const GameCore::Cache::Map::Plot::CityAttributes & GetAttributes(int x, int y);
    // XP2 declaration 0x271c3f0
    static const GameCore::Cache::Map::Plot::CityAttributes & GetAttributes(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x271c410
    static int GetCityIndexFromPlot(const GameCore::Player::ComponentID & kCityID, const GameCore::PlotCoord & kLocation);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::Purchase::ClassParameters::(anonymous union in City_Commands_Purchase.h:44)
namespace GameCore::City::Commands {
union Purchase::ClassParameters::(anonymous union in City_Commands_Purchase.h:44) {
public:
    GameCore::BuildingTypes eBuildingType;  // offset 0x0
    GameCore::UnitTypes eUnitType;  // offset 0x0
    GameCore::DistrictTypes eDistrictType;  // offset 0x0
};
}
#endif // XP2 scaffold
