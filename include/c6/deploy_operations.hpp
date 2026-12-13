#pragma once

#include "c6/relations.hpp"
#include "c6/teleport_operations.hpp"

namespace c6::deploy_operations {

namespace ops = skip_turn;
using unit_operations::Hash;
using unit_operations::Id;
using unit_operations::Registry;
using unit_operations::SingleLocation;
using Movement = movement::PathFeature::Movement;

struct UnitMovements {
    std::vector<Movement> rows{};
    [[nodiscard]] Hash GetCount() const;
    [[nodiscard]] const Movement* At(Hash) const;

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement>
public:
    // XP2 declaration 0x227bcc0
    DefinitionReferenceCollection();
    // XP2 declaration 0x227be00
    ~DefinitionReferenceCollection();
    // No separate body
    DefinitionReferenceCollection(const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement> &);
    // No separate body
    GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement> & operator=(const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement> &);
    // No separate body
    DefinitionReferenceCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement> &&);
    // XP2 declaration 0x22934f0
    GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement> & operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement> && rhs);
    // XP2 declaration 0x2293260
    void push_back(const GameCore::Definition::Feature_UnitMovement * ref);
    // No separate body
    c6::deploy_operations::UnitMovements::iterator begin();
    // No separate body
    c6::deploy_operations::UnitMovements::const_iterator begin() const;
    // No separate body
    c6::deploy_operations::UnitMovements::const_iterator cbegin() const;
    // No separate body
    c6::deploy_operations::UnitMovements::iterator end();
    // No separate body
    c6::deploy_operations::UnitMovements::const_iterator end() const;
    // No separate body
    c6::deploy_operations::UnitMovements::const_iterator cend() const;
    // No separate body
    bool Contains(const GameCore::Definition::Feature_UnitMovement *) const;
#endif // XP2 scaffold
};

struct Feature {
    UnitMovements movements{};
    [[nodiscard]] const UnitMovements& GetUnitMovements() const;
};

[[nodiscard]] bool IsAllowPassthrough(const Movement&);
[[nodiscard]] bool IsAllowDestination(const Movement&);
[[nodiscard]] const char* GetPromotionClass(const initialization::UnitType&);
[[nodiscard]] const CaptureDistrict* FindSlot(std::span<const CaptureDistrict>, Hash);
[[nodiscard]] const CaptureDistrict* FindDistrict(const ImprovementCapture&, Hash);

// Share the live map, rosters, and parent links with ReBase.
struct World {
    const teleport_operations::World& transport;
    const diplomacy::DiplomaticRelations& relations;
    std::map<Id, Feature> features{};

    [[nodiscard]] const initialization::StartingUnit* GetUnit(initialization::Occupant) const;
};

struct Deploy final : unit_operations::PreviewHandler {
    const World& world;
    explicit Deploy(const World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const ops::Context&);
    static std::unique_ptr<Deploy> Create(const World&);
    static bool Register(Registry&, const World&);
    static bool MakeRequest(const Registry&, PlotCoord, ops::Request&);
    std::shared_ptr<ops::Parameters> MakeParameters() const override;
    [[nodiscard]] SingleLocation* EditParameters(ops::Parameters*) const;
    [[nodiscard]] const SingleLocation* GetParameters(const ops::Parameters*) const;
    [[nodiscard]] bool CanDeployInPlot(const ops::Manager&, const Map::Plot*) const;
    void Inspect(const ops::Manager&, PlotCoord origin, Id range, const Map::Plot&, Rebase::Locations&) const;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool,
                  unit_operations::Results* = nullptr) const override;
    void Start(ops::Manager*, const ops::Node&, ops::StartData&) const;
    // Adapter for the queue's non-null interface.
    void Start(ops::Manager& actor, const ops::Node& node, ops::StartData& data) const override {
        Start(&actor, node, data);
    }

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Deploy
public:
    // XP2 declaration 0x2d9c440
    virtual ~Deploy();  // virtual slot 0
#endif // XP2 scaffold
};

struct Patrol {
    using Unit = movement::Unit;
    const movement::Placement& placement;
    // Air defense against the supplied attacker. The unit holds resolved GetCombat(false).
    std::function<Id(const Unit& defender, const Unit& attacker)> defense_modifier_q8;

    [[nodiscard]] bool IsBetterInterceptorThan(const Unit* candidate, const Unit* best,
                                               const Unit* attacker) const;
    [[nodiscard]] const Unit* GetBestInterceptor(PlotCoord, const Unit* excluded, Id defender_owner,
                                                Id attacker_owner, const Unit* attacker, Hash flags) const;
};

} // namespace c6::deploy_operations

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Definition::Feature_UnitMovement
namespace GameCore::Definition {
class Feature_UnitMovement : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2234dc0
    Feature_UnitMovement();
    // XP2 declaration 0x227bfa0
    // XP2 declaration 0x227bfd0
    virtual ~Feature_UnitMovement();  // virtual slot 0
    // No separate body
    Feature_UnitMovement(const GameCore::Definition::Feature_UnitMovement &);
    // No separate body
    Feature_UnitMovement(GameCore::Definition::Feature_UnitMovement &&);
    // No separate body
    GameCore::Definition::Feature_UnitMovement & operator=(const GameCore::Definition::Feature_UnitMovement &);
    // No separate body
    GameCore::Definition::Feature_UnitMovement & operator=(GameCore::Definition::Feature_UnitMovement &&);
    // XP2 declaration 0x22932a0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2234e00
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cc240
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22cc770
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c000
    const char * GetTypeName() const;
    // XP2 declaration 0x2234e10
    void SetIsAllowDestination(bool allowDestination);
    // XP2 declaration 0x2234e20
    void SetIsAllowPassthrough(bool allowPassthrough);
    // No separate body
    const char * GetFeatureType() const;
    // No separate body
    uint32 GetFeatureTypeHash() const;
    // XP2 declaration 0x21f9570
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x231bfd0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_FeatureTypeHash;  // offset 0x18
    String::Basic m_FeatureType;  // offset 0x20
    bool m_AllowDestination : 1;  // offset 0x28
    bool m_AllowPassthrough : 1;  // offset 0x28
};
}
#endif // XP2 scaffold
