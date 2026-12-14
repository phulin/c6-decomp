#include "GameCore/Rules/Buildings/Instance.hpp"
#include "Serialization/MessageStream.hpp"

namespace GameCore::Rules::Buildings {

// Linux XP2 RVA 0x26ac030
Shared::Instance::Instance() = default;

// Linux XP2 RVA 0x2bd3f40
Instance* Get(const std::unique_ptr<Instance>& owner) { return owner.get(); }

// Linux XP2 RVA 0x2bd3f80
Instance::Instance() : last_read_version(0) {}

// Linux XP2 RVA 0x2bd4020
Instance::~Instance() = default;

// Linux XP2 RVA 0x2bd3f50
bool Instance::IsKindOf(std::uint32_t type) const { return type == 0 || type == 0x216c57b7; }

// Linux XP2 RVA 0x2bd3f70
bool Instance::IsFinalKindOf(std::uint32_t type) const { return type == 0x216c57b7; }

// Linux XP2 RVA 0x2bd4040
std::uint32_t Instance::GetID() const { return 0x216c57b7; }

// Linux XP2 RVA 0x2bd3fd0
void Instance::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2bd3fe0
void Instance::InitializePostLoad() {}

// Linux XP2 RVA 0x2bd3ff0
void Instance::Uninitialize(std::unique_ptr<Instance>& owner) { owner.reset(); }

// Linux XP2 RVA 0x2bd3fb0
void Instance::Read(std::istream& input) { Simulation::MessageStream::Read(input, last_read_version); }

// Linux XP2 RVA 0x2bd3fc0
void Instance::Write(std::ostream&) {}

} // namespace GameCore::Rules::Buildings
