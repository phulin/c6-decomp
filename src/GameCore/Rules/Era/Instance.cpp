#include "GameCore/Rules/Era/Instance.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Rules::Era {

// Linux XP2 RVA 0x26adc10
Shared::Instance::Instance() = default;

namespace {
template<class Row>
std::int32_t latest(const Row* row, const Shared::Instance::Eras& eras) {
    if (!row) return -1;
    std::int32_t result = -1, chronology = INT32_MIN;
    const auto consider = [&](const auto* prerequisite) {
        if (!prerequisite) return;
        const auto* era = eras.At(prerequisite->GetEraReference());
        if (era && era->GetChronologyIndex() > chronology) {
            chronology = era->GetChronologyIndex();
            result = static_cast<std::int32_t>(era->GetCollectionIndex());
        }
    };
    consider(row->GetPrereqTechReference());
    consider(row->GetPrereqCivicReference());
    return result;
}
} // namespace

// Linux XP2 RVA 0x26adfb0
std::int32_t Shared::Instance::GetEraOfPrereqs(
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>& rows,
    const Eras& eras, std::uint32_t index) {
    return latest(rows.At(index), eras);
}

// Linux XP2 RVA 0x26ae150
std::int32_t Shared::Instance::GetEraOfPrereqs(
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>& rows,
    const Eras& eras, std::uint32_t index) {
    return latest(rows.At(index), eras);
}

// Linux XP2 RVA 0x2be60e0
Instance* Get(const std::unique_ptr<Instance>& owner) { return owner.get(); }

// Linux XP2 RVA 0x2be6120
Instance::Instance() : last_read_version(0) {}

// Linux XP2 RVA 0x2be61c0
Instance::~Instance() = default;

// Linux XP2 RVA 0x2be60f0
bool Instance::IsKindOf(std::uint32_t type) const { return type == 0 || type == 0xffb92716; }

// Linux XP2 RVA 0x2be6110
bool Instance::IsFinalKindOf(std::uint32_t type) const { return type == 0xffb92716; }

// Linux XP2 RVA 0x2be61e0
std::uint32_t Instance::GetID() const { return 0xffb92716; }

// Linux XP2 RVA 0x2be6170
void Instance::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2be6180
void Instance::InitializePostLoad() {}

// Linux XP2 RVA 0x2be6190
void Instance::Uninitialize(std::unique_ptr<Instance>& owner) { owner.reset(); }

// Linux XP2 RVA 0x2be6150
void Instance::Read(std::istream& input) { Simulation::MessageStream::Read(input, last_read_version); }

// Linux XP2 RVA 0x2be6160
void Instance::Write(std::ostream&) {}

} // namespace GameCore::Rules::Era
