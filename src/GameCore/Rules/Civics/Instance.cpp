#include "GameCore/Rules/Civics/Instance.hpp"
#include "Serialization/MessageStream.hpp"

namespace GameCore::Rules::Civics {

// Linux XP2 RVA 0x2bd85c0
Instance::Instance() : last_read_version(0) {}

// Linux XP2 RVA 0x2bd8660
Instance::~Instance() = default;

// Linux XP2 RVA 0x2bd8590
bool Instance::IsKindOf(std::uint32_t type) const { return type == 0 || type == GetID(); }

// Linux XP2 RVA 0x2bd85b0
bool Instance::IsFinalKindOf(std::uint32_t type) const { return type == GetID(); }

// Linux XP2 RVA 0x2bd8680
std::uint32_t Instance::GetID() const { return 0x2a09e61f; }

// Linux XP2 RVA 0x2bd8610
void Instance::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2bd8620
void Instance::InitializePostLoad() {}

// Linux XP2 RVA 0x2bd8630
void Instance::Uninitialize(std::unique_ptr<Instance>& owner) { owner.reset(); }

// Linux XP2 RVA 0x2bd85f0
void Instance::Read(std::istream& input) { Simulation::MessageStream::Read(input, last_read_version); }

// Linux XP2 RVA 0x2bd8600
void Instance::Write(std::ostream&) {}

} // namespace GameCore::Rules::Civics
