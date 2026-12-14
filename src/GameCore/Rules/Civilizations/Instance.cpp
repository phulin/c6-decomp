#include "GameCore/Rules/Civilizations/Instance.hpp"
#include "Serialization/MessageStream.hpp"

namespace GameCore::Rules::Civilizations {

// Linux XP2 RVA 0x2bd8750
Instance::Instance() : last_read_version(0) {}

// Linux XP2 RVA 0x2bd87f0
Instance::~Instance() = default;

// Linux XP2 RVA 0x2bd8720
bool Instance::IsKindOf(std::uint32_t type) const { return type == 0 || type == 0x2ea66215; }

// Linux XP2 RVA 0x2bd8740
bool Instance::IsFinalKindOf(std::uint32_t type) const { return type == 0x2ea66215; }

// Linux XP2 RVA 0x2bd8810
std::uint32_t Instance::GetID() const { return 0x2ea66215; }

// Linux XP2 RVA 0x2bd87a0
void Instance::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2bd87b0
void Instance::InitializePostLoad() {}

// Linux XP2 RVA 0x2bd87c0
void Instance::Uninitialize(std::unique_ptr<Instance>& owner) { owner.reset(); }

// Linux XP2 RVA 0x2bd8780
void Instance::Read(std::istream& input) { Simulation::MessageStream::Read(input, last_read_version); }

// Linux XP2 RVA 0x2bd8790
void Instance::Write(std::ostream&) {}

} // namespace GameCore::Rules::Civilizations
