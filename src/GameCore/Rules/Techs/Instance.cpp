#include "GameCore/Rules/Techs/Instance.hpp"
#include "Serialization/MessageStream.hpp"

namespace GameCore::Rules::Techs {

// Linux XP2 RVA 0x2bf2380
Instance::Instance() : last_read_version(0) {}

// Linux XP2 RVA 0x2bf2420
Instance::~Instance() = default;

// Linux XP2 RVA 0x2bf2350
bool Instance::IsKindOf(std::uint32_t type) const { return type == 0 || type == GetID(); }

// Linux XP2 RVA 0x2bf2370
bool Instance::IsFinalKindOf(std::uint32_t type) const { return type == GetID(); }

// Linux XP2 RVA 0x2bf2440
std::uint32_t Instance::GetID() const { return 0xe09a3f3c; }

// Linux XP2 RVA 0x2bf23d0
void Instance::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2bf23e0
void Instance::InitializePostLoad() {}

// Linux XP2 RVA 0x2bf23f0
void Instance::Uninitialize(std::unique_ptr<Instance>& owner) { owner.reset(); }

// Linux XP2 RVA 0x2bf23b0
void Instance::Read(std::istream& input) { Simulation::MessageStream::Read(input, last_read_version); }

// Linux XP2 RVA 0x2bf23c0
void Instance::Write(std::ostream&) {}

} // namespace GameCore::Rules::Techs
