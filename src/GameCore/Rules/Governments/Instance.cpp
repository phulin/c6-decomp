#include "GameCore/Rules/Governments/Instance.hpp"
#include "Serialization/MessageStream.hpp"

namespace GameCore::Rules::Governments {

// Linux XP2 RVA 0x2bea760
Instance::Instance() : last_read_version(0) {}

// Linux XP2 RVA 0x2bea800
Instance::~Instance() = default;

// Linux XP2 RVA 0x2bea730
bool Instance::IsKindOf(std::uint32_t type) const { return type == 0 || type == GetID(); }

// Linux XP2 RVA 0x2bea750
bool Instance::IsFinalKindOf(std::uint32_t type) const { return type == GetID(); }

// Linux XP2 RVA 0x2bea820
std::uint32_t Instance::GetID() const { return 0xbf8f7586; }

// Linux XP2 RVA 0x2bea7b0
void Instance::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2bea7c0
void Instance::InitializePostLoad() {}

// Linux XP2 RVA 0x2bea7d0
void Instance::Uninitialize(std::unique_ptr<Instance>& owner) { owner.reset(); }

// Linux XP2 RVA 0x2bea790
void Instance::Read(std::istream& input) { Simulation::MessageStream::Read(input, last_read_version); }

// Linux XP2 RVA 0x2bea7a0
void Instance::Write(std::ostream&) {}

} // namespace GameCore::Rules::Governments
