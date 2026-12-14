#include "GameCore/Game/Components.hpp"
#include "GameCore/Rules/Buildings/Instance.hpp"
#include "GameCore/Rules/Civics/Instance.hpp"
#include "GameCore/Rules/Civilizations/Instance.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Governments/Instance.hpp"
#include "GameCore/Rules/Religions/Instance.hpp"
#include "GameCore/Rules/Techs/Instance.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"

#include <sstream>
#include <stdexcept>

namespace {
template<class Instance>
void lifecycle(std::uint32_t expected) {
    auto owner = std::make_unique<Instance>();
    if (owner->last_read_version || owner->GetID() != expected || !owner->IsKindOf(0) ||
        owner->IsFinalKindOf(0) || !owner->IsKindOf(expected) || !owner->IsFinalKindOf(expected) ||
        owner->IsKindOf(expected + 1) || owner->IsFinalKindOf(expected + 1))
        throw std::runtime_error("rule identity");
    std::istringstream input("abcd!");
    std::ostringstream output;
    owner->Read(input);
    owner->InitializePostLoad();
    owner->Write(output);
    if (owner->last_read_version != 0x64636261 || input.peek() != '!' || !output.str().empty())
        throw std::runtime_error("rule stream");
    owner->Initialize();
    if (owner->last_read_version) throw std::runtime_error("rule initialization");
    Instance receiver;
    receiver.Uninitialize(owner);
    if (owner) throw std::runtime_error("rule release");
    receiver.Uninitialize(owner);
}

template<class Row>
void prereqs() {
    using namespace GameCore::Definition;
    DefinitionCollectionWithTypeIndex<Row> rows;
    DefinitionCollectionWithTypeIndex<Era> eras;
    rows.m_Definitions.emplace_back(std::make_unique<Row>());
    auto& row = *rows.m_Definitions.front();
    const auto query = [&](std::uint32_t i) {
        return GameCore::Rules::Era::Shared::Instance::GetEraOfPrereqs(rows, eras, i);
    };
    if (query(0) != -1 || query(UINT32_MAX) != -1) throw std::runtime_error("missing prerequisite");
    Technology tech{};
    Civic civic{};
    row.m_PrereqTechReference = &tech;
    row.m_PrereqCivicReference = &civic;
    tech.SetEraReference(0);
    civic.SetEraReference(1);
    for (auto index : {5u, 3u}) {
        auto& era = eras.m_Definitions.emplace_back(std::make_unique<Era>());
        era->m_CollectionIndex = index;
        era->m_ChronologyIndex = INT32_MIN;
    }
    if (query(0) != -1) throw std::runtime_error("minimum chronology");
    eras.m_Definitions[0]->m_ChronologyIndex = -3;
    eras.m_Definitions[1]->m_ChronologyIndex = -3;
    if (query(0) != 5) throw std::runtime_error("technology wins tie");
    eras.m_Definitions[1]->m_ChronologyIndex = 4;
    if (query(0) != 3) throw std::runtime_error("later civic");
    civic.SetEraReference(-1);
    if (query(0) != 5) throw std::runtime_error("invalid civic era");
}
}

int main() {
    using namespace GameCore::Rules;
    GameCore::Rules::Manager manager;
    for (auto name : {"BUILDINGS", "CIVICS", "CIVILIZATIONS", "ERA", "GOVERNMENTS", "RELIGIONS", "TECHS"})
        manager.Register(name, {});
    manager.Initialize();
    manager.InitializePostLoad();
    for (const auto& entry : manager.entries)
        if (!entry.GetInstance()) throw std::runtime_error("missing built-in rule");
    manager.Uninitialize();
    if (!manager.entries.empty()) throw std::runtime_error("registered rule release");
    prereqs<GameCore::Definition::District>();
    prereqs<GameCore::Definition::Policy>();
    lifecycle<Buildings::Instance>(0x216c57b7);
    {
        auto owner = std::make_unique<Buildings::Instance>();
        if (Buildings::Get(owner) != owner.get()) throw std::runtime_error("bound buildings");
        owner.reset();
        if (Buildings::Get(owner)) throw std::runtime_error("unbound buildings");
    }
    lifecycle<Civics::Instance>(0x2a09e61f);
    lifecycle<Civilizations::Instance>(0x2ea66215);
    lifecycle<Era::Instance>(0xffb92716);
    {
        auto owner = std::make_unique<Era::Instance>();
        if (Era::Get(owner) != owner.get()) throw std::runtime_error("bound era");
        owner.reset();
        if (Era::Get(owner)) throw std::runtime_error("unbound era");
    }
    lifecycle<Governments::Instance>(0xbf8f7586);
    lifecycle<Religions::Instance>(0x64423157);
    lifecycle<Techs::Instance>(0xe09a3f3c);
}
