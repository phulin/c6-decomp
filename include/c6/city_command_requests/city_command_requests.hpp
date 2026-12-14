#pragma once

#include "GameCore/SharedParameters/shared_parameters.hpp"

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
    const Definitions& definitions;
};

struct Parameters : GameCore::SharedParameters::Instance {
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

};

struct SetFocus final : Parameters {
    CityCommand::Focus focus;
    SetFocus();
    static std::shared_ptr<Parameters> MakeParameters();
    bool Read(const Inputs&) override;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    CityCommand::Payload Decode(const Map*) const override { return focus; }

};

struct ManageCitizen final : Parameters {
    CityCommand::Location location;
    ManageCitizen();
    static std::shared_ptr<Parameters> MakeParameters();
    bool Read(const Inputs&) override;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    CityCommand::Payload Decode(const Map*) const override { return location; }

};

struct SwapTileOwner final : Parameters {
    CityCommand::Location location;
    SwapTileOwner();
    static std::shared_ptr<Parameters> MakeParameters();
    bool Read(const Inputs&) override;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    CityCommand::Payload Decode(const Map*) const override { return location; }

};

struct Destroy final : Parameters {
    Id directive;
    Destroy();
    static std::shared_ptr<Parameters> MakeParameters();
    bool Read(const Inputs&) override;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    CityCommand::Payload Decode(const Map*) const override { return directive; }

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

};

struct Request : Command {
    bool from_user;
    Request();
    Request(const Request&) = default;
    // Linux XP2 RVA 0x2d21380
    Request& operator=(const Request&) = default;
    void Write(std::ostream&) const;
    void Read(std::istream&, const CityCommandRegistry&);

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

};

} // namespace c6::city_command_requests
