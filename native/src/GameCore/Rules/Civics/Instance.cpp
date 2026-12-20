#include "GameCore/Rules/Civics/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2bd8620
void GameCore::Rules::Civics::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Civics {

// Linux XP2 RVA 0x2bd8590
bool Instance::IsKindOf(uint type) const { return type == 0 || type == GetID(); }

// Linux XP2 RVA 0x2bd85b0
bool Instance::IsFinalKindOf(uint type) const { return type == GetID(); }

// Linux XP2 RVA 0x2bd8680
uint Instance::GetID() const { return 0x2a09e61f; }

} // namespace GameCore::Rules::Civics

// Linux XP2 RVA 0x2bd8600
void GameCore::Rules::Civics::Instance::Write(::Serialization::OStream &) {}
