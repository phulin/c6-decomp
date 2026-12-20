#include "GameCore/Definition/Project.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2241fc0
std::unique_ptr<Project> Project::Create() {
    return std::make_unique<Project>();
}

// Linux XP2 RVA 0x227eac0
// Linux XP2 RVA 0x227eba0
Project::~Project() = default;

// Linux XP2 RVA 0x285f7a0
const GameCore::Definition::Building* Project::GetVisualBuildingReference() const {
    return m_VisualBuildingReference;
}

} // namespace GameCore::Definition
