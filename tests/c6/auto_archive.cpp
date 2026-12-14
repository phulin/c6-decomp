#include "c6/auto_archive.hpp"
#include "c6/auto_variable.hpp"

#include <stdexcept>
#include <type_traits>

namespace {
struct Owner {};
struct OtherOwner {};
using Flag = c6::FAutoVariable<bool, Owner>;
static_assert(std::is_base_of_v<c6::FAutoVariableBase, Flag>);
static_assert(!std::is_same_v<Flag, c6::FAutoVariable<bool, OtherOwner>>);
static_assert(sizeof(Flag) == 0x18);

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
    c6::FAutoArchiveClassContainer<Owner> container(owner, "archive");
    c6::FAutoArchive& archive = container;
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
}
