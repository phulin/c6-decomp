#pragma once

#include "GameCore/Messages/BaseMessage.hpp"
#include "Data/TypedVariant.hpp"

#include "XP2/Types.hpp"

#include "GameCore/SharedParameters.hpp"

#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/City/Commands/Manager.hpp"

#include <iosfwd>

namespace Simulation::Initialization { struct StartingGrants; }

namespace Simulation::CityCommandRequests {
using Hash = CityCommand::Hash;
using Id = std::int32_t;
using Target = GameCore::Player::ComponentID;
// Preserve the scalar command keys and carry non-scalar fields through the same request.
struct Arguments : std::map<Hash, Hash> {
    using std::map<Hash, Hash>::map;
    ::Data::TypedVariantMap fields{};
};

namespace Key {
inline constexpr Hash flags = 0xc65a8ea6, modifiers = 0x97b20a17, directive = 0x7d835547,
    x = 0x53777b05, y = 0x4a6c4a44, yield = 0x2b8aba02, enabled = 0xd6fcf3e4,
    citizen = 0x3e129982, plot = 0xd17440ae, swap = 0xe40e23e4, building = 0xb5361112,
    unit = 0x8ec26d13, district = 0x5fae19ef, formation = 0x7ec3eadf, name = 0xd98081f5;
}

// Ordered type hashes and the live unit collection. Find accepts indices too.
struct Definitions {
    const Initialization::StartingGrants& grants;
    std::span<const Hash> buildings{}, districts{};
    [[nodiscard]] const Hash* BuildingAt(Hash index) const;
    [[nodiscard]] Id FindBuildingByName(const char* name) const;
    [[nodiscard]] Hash BuildingSize() const;
    [[nodiscard]] Hash GetBuildingCount() const;
    [[nodiscard]] const Hash* DistrictAt(Hash index) const;
    [[nodiscard]] Id FindDistrictByName(const char* name) const;
    [[nodiscard]] Hash DistrictSize() const;
    [[nodiscard]] Hash GetDistrictCount() const;
    [[nodiscard]] Id FindBuildingIndex(Hash) const;
    [[nodiscard]] Id FindBuildingIndex(const char*) const;
    [[nodiscard]] Id FindDistrictIndex(Hash) const;
    [[nodiscard]] Id FindDistrictIndex(const char*) const;
    [[nodiscard]] Id FindBuilding(Hash) const;
    [[nodiscard]] Id FindDistrict(Hash) const;

};

struct Inputs {
    const Arguments& args;
    const Definitions* definitions = nullptr;

    explicit Inputs(const Arguments& args) : args(args) {}
    Inputs(const Arguments& args, const Definitions& defs) : args(args), definitions(&defs) {}
};

struct Parameters : GameCore::SharedParameters::Instance {
    bool Read(Serialization::IStream&) override;
    bool Write(Serialization::OStream&) const override;
    bool Read(const ::Data::TypedVariantMap&) override;
    virtual ~Parameters() = default;
    virtual bool Read(const Inputs&) = 0;
    virtual bool Write(std::ostream&) const = 0;
    virtual bool Read(std::istream&) = 0;
    [[nodiscard]] virtual CityCommand::Payload Decode(const GameCore::Map::IInstance*) const = 0;
};

struct RangeAttack final : Parameters {
    PlotCoord location;
    RangeAttack();
    ~RangeAttack() override;
    // XP2 declaration 0x281ded0
    std::string toString() const override;
    static std::shared_ptr<Parameters> MakeParameters();
    bool Read(const Inputs&) override;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    CityCommand::Payload Decode(const GameCore::Map::IInstance*) const override;

};

struct SetFocus final : Parameters {
    CityCommand::Focus focus;
    SetFocus();
    ~SetFocus() override;
    // XP2 declaration 0x2819660
    std::string toString() const override;
    static std::shared_ptr<Parameters> MakeParameters();
    bool Read(const Inputs&) override;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    CityCommand::Payload Decode(const GameCore::Map::IInstance*) const override;

};

struct ManageCitizen final : Parameters {
    CityCommand::Location location;
    ManageCitizen();
    ~ManageCitizen() override;
    // XP2 declaration 0x281a930
    std::string toString() const override;
    static std::shared_ptr<Parameters> MakeParameters();
    bool Read(const Inputs&) override;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    CityCommand::Payload Decode(const GameCore::Map::IInstance*) const override;

};

struct SwapTileOwner final : Parameters {
    CityCommand::Location location;
    SwapTileOwner();
    ~SwapTileOwner() override;
    // XP2 declaration 0x281ec20
    std::string toString() const override;
    static std::shared_ptr<Parameters> MakeParameters();
    bool Read(const Inputs&) override;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    CityCommand::Payload Decode(const GameCore::Map::IInstance*) const override;

};

struct Destroy final : Parameters {
    Id directive;
    Destroy();
    ~Destroy() override;
    // XP2 declaration 0x2819c60
    std::string toString() const override;
    static std::shared_ptr<Parameters> MakeParameters();
    bool Read(const Inputs&) override;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    CityCommand::Payload Decode(const GameCore::Map::IInstance*) const override;

};

// XP2 inherits XP1's purchase parameters. Keep the coordinates until dispatch.
struct PurchaseBase : Parameters {
    PlotCoord location;
    Id kind, index, formation;
    PurchaseYield yield;
    PurchaseBase();
    ~PurchaseBase() override;
    bool Read(const Inputs&) override;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    CityCommand::Payload Decode(const GameCore::Map::IInstance*) const override;
    // XP2 declaration 0x281cbd0
    std::string toString() const override;
protected:
    bool ReadFields(const Inputs&, bool districts);
    bool WriteFields(std::ostream&, bool districts) const;
    bool ReadFields(std::istream&, bool districts);
};

struct Purchase final : PurchaseBase {
    Purchase();
    ~Purchase() override;
    // XP2 declaration 0x28209d0
    std::string toString() const override;
    static std::shared_ptr<Parameters> MakeParameters();
    bool Read(const Inputs&) override;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
};

}

namespace GameCore::City::Commands {

struct Command {
    Simulation::CityCommandRequests::Id type;
    std::shared_ptr<Simulation::CityCommandRequests::Parameters> parameters;
    Simulation::CityCommandRequests::Id flags;
    Command();
    Command(const Command&) = default;
    // Linux XP2 RVA 0x2d21460
    Command& operator=(const Command&) = default;
    [[nodiscard]] Simulation::CityCommand Decode(const GameCore::Map::IInstance*) const;

    // Linux XP2 RVA 0x1fe4bf0
    ~Command() = default;
};

} // namespace GameCore::City::Commands

namespace Simulation::CityCommandRequests {

struct Request : GameCore::City::Commands::Command {
    bool from_user;
    Request();
    Request(const Request&) = default;
    // Linux XP2 RVA 0x2d21380
    Request& operator=(const Request&) = default;
    void Write(std::ostream&) const;
    void Read(std::istream&, const GameCore::City::Commands::Manager&);

};

struct World {
    CityTransfer::World& transfers;
    const GameCore::City::Commands::Manager& handlers = GameCore::City::Commands::Manager::XP2();
    std::function<std::optional<Hash>(WorkerCityID district)> district_city{};
    std::function<CityCommandContext(GameCore::City::Instance&)> context{};
    std::function<const CityPurchase*(GameCore::City::Instance&)> purchase{};

    [[nodiscard]] std::optional<CityCommandContext> Resolve(Target) const;
    [[nodiscard]] CityCommandManager Manager(const CityCommandContext&) const;
};

}

namespace GameCore::Messages {

struct CityCommand : BaseMessage {
    static constexpr Simulation::CityCommandRequests::Hash type = 0x346b0a13;
    Simulation::CityCommandRequests::Target target;
    Simulation::CityCommandRequests::Request request;
    CityCommand();
    static const char* GetInstanceName();
    CityCommand(Simulation::CityCommandRequests::Target, const Simulation::CityCommandRequests::Request&);
    [[nodiscard]] BaseMessage* CreateMessage() override;
    bool GetUnreadiesTurn() const override;
    void Init(Simulation::CityCommandRequests::Target, const Simulation::CityCommandRequests::Request&);
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&, const GameCore::City::Commands::Manager&);
    void Execute(const Simulation::CityCommandRequests::World&) const;

public:
    ~CityCommand() override;
    // XP2 declaration 0x2d21290
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages

namespace Simulation::CityCommandRequests {

struct Cache {
    const World& world;
    Definitions definitions;
    std::function<bool(Id)> turn_active;
    std::function<void(const GameCore::Messages::CityCommand&)> broadcast;
    [[nodiscard]] bool CanStartCommand(Target, Hash, const Arguments&, bool preview = false,
        CityCommandResults* = nullptr) const;
    void RequestCommand(Target, Hash, const Arguments&) const;
};

}

namespace GameCore::Exports {

struct CityCommands {
    const Simulation::CityCommandRequests::Cache& cache;
    [[nodiscard]] bool CanStart(Simulation::CityCommandRequests::Target, Simulation::CityCommandRequests::Hash, const Simulation::CityCommandRequests::Arguments&, bool preview = false,
        Simulation::CityCommandResults* = nullptr) const;
    void Request(Simulation::CityCommandRequests::Target, Simulation::CityCommandRequests::Hash, const Simulation::CityCommandRequests::Arguments&) const;

public:
    // XP2 declaration 0x2c7b250
    static void Deallocate(void * p);
    // XP2 declaration 0x2c7b260
    static void* Allocate(size_t bytes);
    // XP2 declaration 0x2c7b270
    static void Construct();
    // XP2 declaration 0x2c7b290
    void Destruct();
    // XP2 declaration 0x2c7b2a0
    void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c7b300
    void Destroy();
    // XP2 declaration 0x2c7b590
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7b5a0
    unsigned int DecrementReference();
};

} // namespace GameCore::Exports
