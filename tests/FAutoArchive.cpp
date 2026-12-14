#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"

#include <memory>
#include <stdexcept>
#include <type_traits>

namespace {
struct Owner {};
struct OtherOwner {};
using Flag = FAutoVariable<bool, Owner>;
static_assert(std::is_base_of_v<FAutoVariableBase, Flag>);
static_assert(!std::is_same_v<Flag, FAutoVariable<bool, OtherOwner>>);
static_assert(sizeof(Flag) == 0x18);

// The host may inspect a value during Release. Destruction of the last
// field must finish before automatic archive detachment.
struct BoundOwner {
    FAutoArchiveClassContainer<BoundOwner> archive;
    FAutoVariable<std::shared_ptr<int>, BoundOwner> value{"value", archive, std::make_shared<int>(7)};
    explicit BoundOwner(Simulation::ArchiveSync& sync) : archive(*this, "bound", &sync) {}
};

void lifetime(bool close_early) {
    struct Observer final : Simulation::ArchiveSync {
        std::weak_ptr<int> value;
        unsigned releases = 0, detaches = 0;
        bool live_at_release = false, live_at_detach = false;
        void Register(FAutoArchive&, const FAutoArchive::Variable& field) override {
            value = *static_cast<const std::shared_ptr<int>*>(field.value);
        }
        void Release(FAutoArchive& archive, const FAutoArchive::Variable& field) noexcept override {
            ++releases;
            live_at_release = !value.expired() && field.name == "value" && archive.variables.size() == 1;
        }
        void Detach(FAutoArchive&) noexcept override {
            ++detaches;
            live_at_detach = !value.expired();
        }
    } observer;
    {
        BoundOwner owner(observer);
        if (close_early) {
            owner.archive.Close();
            if (observer.value.expired() || !owner.archive.variables.empty() || owner.archive.sync)
                throw std::runtime_error("explicit close must leave the member alive and unbound");
        }
    }
    if (observer.releases != 1 || observer.detaches != 1 || !observer.live_at_release ||
        observer.live_at_detach != close_early || !observer.value.expired())
        throw std::runtime_error("bound field lifetime during archive teardown");
}

void strings() {
    AutoVariableString empty;
    if (!empty.empty()) throw std::runtime_error("default string");

    char text[] = "archive name longer than the short string buffer";
    AutoVariableString name(text);
    text[0] = 'X';
    AutoVariableString copy(name);
    if (&(empty = copy) != &empty) throw std::runtime_error("assignment result");
    copy[0] = 'Y';
    if (name.front() != 'a' || empty != name || copy == name)
        throw std::runtime_error("archive strings own independent characters");
}

void header() {
    Owner owner;
    FAutoArchiveClassContainer<Owner> container(owner, "archive");
    FAutoArchive& archive = container;
    if (&container.m_classInstance != &owner || archive.owner != &owner || archive.sync)
        throw std::runtime_error("local archive binding");
    auto& header = archive.getHeader();
    archive.SetID(0xfedcba9876543210ULL);
    header.SetPriority(0xff);
    if (header.m_priority != 0xff || header.m_typeName != "archive" ||
        header.GetID() != 0xfedcba9876543210ULL || archive.GetID() != header.GetID())
        throw std::runtime_error("archive header fields");
    header.m_id = 1;
    if (archive.GetID() != 1) throw std::runtime_error("shared archive header");
}
} // namespace

int main() {
    strings();
    header();
    lifetime(false);
    lifetime(true);
}
