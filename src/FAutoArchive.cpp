#include "GameCore/Interfaces/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "FAutoArchive.hpp"

// Linux XP2 RVA 0x2824770
FGameSyncInterface* AutoVariable::GetSyncManager() {
    return GameCore::Context::Globals::GetEngineUtility()->GetGameSyncManager();
}

// Linux XP2 RVA 0x1fe9950
FGameSyncInterface* FAutoArchive::GetGameSyncManager() { return gameSyncManager; }

// Linux XP2 RVA 0x1fd0e10
std::uint64_t FAutoArchiveHeader::GetID() const { return m_id; }

// Linux XP2 RVA 0x1fe5c50
void FAutoArchiveHeader::SetPriority(std::uint8_t priority) { m_priority = priority; }

FAutoArchive::DeltaVariable::DeltaVariable(FAutoArchive& archive, Variable& field) : archive(archive), field(field) {}

void FAutoArchive::NotifyDeltaDesync(std::size_t index) {
    auto& field = variables.at(index);
    if (field.onDeltaDesync) {
        DeltaVariable bound(*this, field);
        field.onDeltaDesync(&bound);
    }
}

// Linux XP2 RVA 0x1fe5c40
FAutoArchiveHeader& FAutoArchive::getHeader() { return header; }

// Linux XP2 RVA 0x1fe9980
std::uint64_t FAutoArchive::GetID() const { return header.GetID(); }

void FAutoArchive::load(Serialization::IStream& input) {
    if (!loadFields) throw std::logic_error("archive has no field reader");
    loadFields(owner, input);
}

FAutoArchive::FAutoArchive(void* owner, const char* name, Simulation::ArchiveSync* sync)
    : owner(owner), sync(sync),
      gameSyncManager(GameCore::Context::Globals::GetEngineUtility() ? AutoVariable::GetSyncManager() : nullptr),
      header{0, name} {
    if (sync) sync->Attach(*this);
}

void FAutoArchive::Register(std::string_view key, const void* field) {
    variables.push_back({key, field});
    try {
        if (sync) sync->Register(*this, variables.back());
    } catch (...) {
        variables.pop_back();
        throw;
    }
}

void FAutoArchive::SetID(std::uint64_t value) {
    header.m_id = value;
    if (sync) sync->SetID(*this);
}

void FAutoArchive::ReleaseLast() noexcept {
    if (sync) sync->Release(*this, variables.back());
    variables.pop_back();
}

FAutoArchive::~FAutoArchive() { Close(); }

void FAutoArchive::Close() noexcept {
    while (!variables.empty()) ReleaseLast();
    if (sync) sync->Detach(*this);
    sync = nullptr;
}

namespace Simulation {

void ArchiveSync::Attach(FAutoArchive&) {}

void ArchiveSync::Register(FAutoArchive&, const FAutoArchive::Variable&) {}

void ArchiveSync::SetID(FAutoArchive&) {}

void ArchiveSync::Release(FAutoArchive&, const FAutoArchive::Variable&) noexcept {}

void ArchiveSync::Detach(FAutoArchive&) noexcept {}

} // namespace Simulation
