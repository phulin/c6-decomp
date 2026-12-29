#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "CivTech/Libs/Types/Types_GUID.h"

#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace {

using namespace GameEffects;

struct Probe : IModifierObject, IGameInterface {
    bool reported = false;
    unsigned calls = 0;
    ModifierObjectInterfaceTypeId last{};

    IModifierObjectInterface* QueryInterface(const ModifierObjectInterfaceTypeId& id, bool report) override {
        ++calls;
        last = id;
        reported = report;
        return id == IGameInterface::GetInterfaceTypeId() ? static_cast<IGameInterface*>(this) : nullptr;
    }

    GameCore::Game::Instance* EditGame() override { std::abort(); }
    const GameCore::Game::Instance* GetGame() const override { std::abort(); }
    ModifierObjectTypeId GetTypeId() const override { std::abort(); }
    ModifierObjectReference GetPrimaryObject() override { std::abort(); }
    int GetInstanceId() const override { std::abort(); }
    void SetInstanceId(int) override { std::abort(); }
    std::string GetName() const override { std::abort(); }
    std::string GetTypeName() const override { std::abort(); }
    std::string ToString() const override { std::abort(); }
    bool IsTemporary() const override { std::abort(); }
    void MarkAsOwner(int) override { std::abort(); }
    void ClearOwner(int) override { std::abort(); }
    const std::vector<int> & GetOwnedModifiers() const override { std::abort(); }
    void MarkAsAffected(const ModifierId &, int) override { std::abort(); }
    void ClearAffected(int) override { std::abort(); }
    void GetModifiersAffecting(const ModifierId &, std::vector<int> &) const override { std::abort(); }
    void GetModifiersAffecting(std::vector<int> &) const override { std::abort(); }
    RequirementReference GetRequirement(const RequirementId &, int) const override { std::abort(); }
    RequirementSetReference GetRequirementSet(const RequirementSetId &, int) const override { std::abort(); }
    void CacheRequirement(RequirementReference) override { std::abort(); }
    void CacheRequirementSet(RequirementSetReference) override { std::abort(); }
    bool Equals(const IModifierObject &) const override { std::abort(); }
    bool operator<(const IModifierObject &) const override { std::abort(); }
    bool operator==(const IModifierObject &) const override { std::abort(); }
    SignalWithObject & GetOnDestroyed() override { std::abort(); }
};

void checkDispatch() {
    Probe probe;
    IModifierObject& object = probe;
    assert(object.QueryInterface<IGameInterface>() == static_cast<IGameInterface*>(&probe));
    assert(probe.calls == 1 && probe.reported);
    assert(object.TryQueryInterface<IDistrictInterface>() == nullptr);
    assert(probe.calls == 2 && !probe.reported && probe.last == IDistrictInterface::GetInterfaceTypeId());
    assert(object.QueryInterface<IDistrictInterface>() == nullptr);
    assert(probe.calls == 3 && probe.reported && probe.last == IDistrictInterface::GetInterfaceTypeId());
}

// Check the complete GUID representation returned to XP2 callers on x86-64.
void check(Types::guid_t id, std::uint64_t low, std::uint64_t high) {
    const std::uint64_t expected[] = {low, high};
    static_assert(sizeof(id) == sizeof(expected));
    assert(std::memcmp(&id, expected, sizeof(id)) == 0);
}

} // namespace

int main() {
    checkDispatch();
    using namespace GameEffects;
    check(IDistrictInterface::GetInterfaceTypeId(), 0x461ea2693572089eULL, 0x4b04cdf63e801bbdULL);
    check(IReligionInterface::GetInterfaceTypeId(), 0x45a4e3945fc363c4ULL, 0x98a208353ded3fa4ULL);
    check(IRandomInterface::GetInterfaceTypeId(), 0x4b78331698880eb5ULL, 0x643948eb8e6a1bbeULL);
    check(IUnitDeathInterface::GetInterfaceTypeId(), 0x4134b5a78d36ca24ULL, 0xcf59d8cde201efafULL);
    check(IAllianceInterface::GetInterfaceTypeId(), 0x4330895d9e5242bbULL, 0xfe69add9e4314994ULL);
    check(IEmergencyInterface::GetInterfaceTypeId(), 0x4b20dee84bca2f4dULL, 0xa56d192c67aad9aaULL);
    check(ITradeRouteInterface::GetInterfaceTypeId(), 0x4ac89b7f80a83c2aULL, 0x2a3557e3e180aaa7ULL);
}
