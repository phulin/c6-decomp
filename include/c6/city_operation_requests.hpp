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

};

void RequestCityOperation(const Cache&, Id, Hash city, Hash operation, const BuildFields&);

} // namespace city_operations
} // namespace c6
