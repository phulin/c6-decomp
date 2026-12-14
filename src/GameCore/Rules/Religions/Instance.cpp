#include "GameCore/Rules/Religions/Instance.hpp"
#include "Serialization/MessageStream.hpp"

namespace GameCore::Rules::Religions {

// Linux XP2 RVA 0x2bf21f0
Instance::Instance() : last_read_version(0) {}

// Linux XP2 RVA 0x2bf2290
Instance::~Instance() = default;

// Linux XP2 RVA 0x2bf21c0
bool Instance::IsKindOf(std::uint32_t type) const { return type == 0 || type == GetID(); }

// Linux XP2 RVA 0x2bf21e0
bool Instance::IsFinalKindOf(std::uint32_t type) const { return type == GetID(); }

// Linux XP2 RVA 0x2bf22b0
std::uint32_t Instance::GetID() const { return 0x64423157; }

// Linux XP2 RVA 0x2bf2240
void Instance::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2bf2250
void Instance::InitializePostLoad() {}

// Linux XP2 RVA 0x2bf2260
void Instance::Uninitialize(std::unique_ptr<Instance>& owner) { owner.reset(); }

// Linux XP2 RVA 0x2bf2220
void Instance::Read(std::istream& input) { Simulation::MessageStream::Read(input, last_read_version); }

// Linux XP2 RVA 0x2bf2230
void Instance::Write(std::ostream&) {}

} // namespace GameCore::Rules::Religions
