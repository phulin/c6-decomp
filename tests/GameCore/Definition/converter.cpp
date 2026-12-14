#include "GameCore/Definition/converter.hpp"
#include "c6/plot_yield/plot_yield.hpp"

#include <stdexcept>
#include <string_view>

namespace {
void check(bool ok, const char* label) {
    if (!ok) throw std::runtime_error(label);
}
}

int main() {
    using U = GameCore::Definition::Utility;
    check(U::NameToBeliefClassType(0x7fa7256eu) == 0, "BeliefClassType 0");
    check(U::NameToBeliefClassType(0xe48fe0b5u) == 1, "BeliefClassType 1");
    check(U::NameToBeliefClassType(0x2bff8a3fu) == 2, "BeliefClassType 2");
    check(U::NameToBeliefClassType(0xb1a49953u) == 3, "BeliefClassType 3");
    check(U::NameToBeliefClassType(0x0ce5068cu) == 4, "BeliefClassType 4");
    check(U::NameToBeliefClassType(0) == -1, "BeliefClassType unknown");
    check(U::NameToCostProgressionModel(0x33b005a1u) == 0, "CostProgressionModel 0");
    check(U::NameToCostProgressionModel(0x12897359u) == 1, "CostProgressionModel 1");
    check(U::NameToCostProgressionModel(0xc3359851u) == 2, "CostProgressionModel 2");
    check(U::NameToCostProgressionModel(0x20325b0cu) == 3, "CostProgressionModel 3");
    check(U::NameToCostProgressionModel(0xe3b02906u) == 4, "CostProgressionModel 4");
    check(U::NameToCostProgressionModel(0xf594ad38u) == 5, "CostProgressionModel 5");
    check(U::NameToCostProgressionModel(0xe8a4b88du) == 6, "CostProgressionModel 6");
    check(U::NameToCostProgressionModel(0x582cdfd9u) == 7, "CostProgressionModel 7");
    check(U::NameToCostProgressionModel(0xb0746159u) == 8, "CostProgressionModel 8");
    check(U::NameToCostProgressionModel(0) == -1, "CostProgressionModel unknown");
    check(U::NameToDirectionType(0xd5c38cb8u) == 0, "DirectionType 0");
    check(U::NameToDirectionType(0x4aa783a4u) == 1, "DirectionType 1");
    check(U::NameToDirectionType(0x4deb1710u) == 2, "DirectionType 2");
    check(U::NameToDirectionType(0xb0f220d8u) == 3, "DirectionType 3");
    check(U::NameToDirectionType(0xb7beb46cu) == 4, "DirectionType 4");
    check(U::NameToDirectionType(0x28dabb70u) == 5, "DirectionType 5");
    check(U::NameToDirectionType(0) == -1, "DirectionType unknown");
    U::SlotIds slots;
    slots.artifact = 12;
    check(U::NameToGreatWorkSlotType(0x6868a539u, slots) == 12, "Slot artifact");
    slots.cathedral = 13;
    check(U::NameToGreatWorkSlotType(0x6db6854cu, slots) == 13, "Slot cathedral");
    slots.art = 14;
    check(U::NameToGreatWorkSlotType(0x699389cbu, slots) == 14, "Slot art");
    slots.relic = 15;
    check(U::NameToGreatWorkSlotType(0x8abfc848u, slots) == 15, "Slot relic");
    slots.palace = 16;
    check(U::NameToGreatWorkSlotType(0xc8609506u, slots) == 16, "Slot palace");
    slots.music = 17;
    check(U::NameToGreatWorkSlotType(0x2f6c7bc9u, slots) == 17, "Slot music");
    slots.product = 18;
    check(U::NameToGreatWorkSlotType(0x3e60d2deu, slots) == 18, "Slot product");
    slots.hero = 19;
    check(U::NameToGreatWorkSlotType(0xd8878949u, slots) == 19, "Slot hero");
    slots.writing = 20;
    check(U::NameToGreatWorkSlotType(0x00b22be8u, slots) == 20, "Slot writing");
    check(U::NameToGreatWorkSlotType(0, slots) == -1, "Slot unknown");
    U::ObjectIds objects;
    objects.music = 12;
    check(U::NameToGreatWorkObjectType(0xb487a51fu, objects) == 12, "Object music");
    objects.writing = 13;
    check(U::NameToGreatWorkObjectType(0xb6bb2d49u, objects) == 13, "Object writing");
    objects.artifact = 14;
    check(U::NameToGreatWorkObjectType(0xc90f3f41u, objects) == 14, "Object artifact");
    objects.portrait = 15;
    check(U::NameToGreatWorkObjectType(0x14aa6b96u, objects) == 15, "Object portrait");
    objects.landscape = 16;
    check(U::NameToGreatWorkObjectType(0x1e0e0bf4u, objects) == 16, "Object landscape");
    objects.hero = 17;
    check(U::NameToGreatWorkObjectType(0x579bef89u, objects) == 17, "Object hero");
    objects.product = 18;
    check(U::NameToGreatWorkObjectType(0x8869d47fu, objects) == 18, "Object product");
    objects.religious = 19;
    check(U::NameToGreatWorkObjectType(0xaca72322u, objects) == 19, "Object religious");
    objects.sculpture = 20;
    check(U::NameToGreatWorkObjectType(0x05afb7a8u, objects) == 20, "Object sculpture");
    objects.relic = 21;
    check(U::NameToGreatWorkObjectType(0x1154169eu, objects) == 21, "Object relic");
    check(U::NameToGreatWorkObjectType(0, objects) == -1, "Object unknown");
    check(std::string_view(U::GreatPersonActionAttachmentTargetTypeToName(-1)) ==
          "NO_GREAT_PERSON_ACTION_ATTACHMENT_TARGET", "attachment -1");
    check(std::string_view(U::GreatPersonActionAttachmentTargetTypeToName(0)) ==
          "GREAT_PERSON_ACTION_ATTACHMENT_TARGET_PLAYER", "attachment 0");
    check(std::string_view(U::GreatPersonActionAttachmentTargetTypeToName(1)) ==
          "GREAT_PERSON_ACTION_ATTACHMENT_TARGET_DISTRICT_IN_TILE", "attachment 1");
    check(std::string_view(U::GreatPersonActionAttachmentTargetTypeToName(2)) ==
          "GREAT_PERSON_ACTION_ATTACHMENT_TARGET_DISTRICT_WONDER_IN_TILE", "attachment 2");
    check(std::string_view(U::GreatPersonActionAttachmentTargetTypeToName(3)) ==
          "GREAT_PERSON_ACTION_ATTACHMENT_TARGET_UNIT_GREATPERSON", "attachment 3");
    check(std::string_view(U::GreatPersonActionAttachmentTargetTypeToName(4)) ==
          "GREAT_PERSON_ACTION_ATTACHMENT_TARGET_UNIT_DOMAIN_MILITARY_IN_TILE", "attachment 4");
    check(std::string_view(U::GreatPersonActionAttachmentTargetTypeToName(5)) ==
          "GREAT_PERSON_ACTION_ATTACHMENT_TARGET_CITY", "attachment 5");
    check(std::string_view(U::GreatPersonActionAttachmentTargetTypeToName(6)) ==
          "NO_GREAT_PERSON_ACTION_ATTACHMENT_TARGET", "attachment 6");
    c6::plot_yield::Definitions definitions{};
    definitions.resources.resize(3);
    definitions.resources[0].class_name = "RESOURCECLASS_BONUS";
    definitions.resources[1].class_name = "RESOURCECLASS_ARTIFACT";
    definitions.resources[2].class_name = "RESOURCECLASS_LEY_LINE";
    for (int id = -1; id < 3; ++id)
        check(U::IsResourceBonus(id, definitions) == (id == 0), "Bonus resource");
    for (int id = -1; id < 3; ++id)
        check(U::IsResourceArtifact(id, definitions) == (id == 1), "Artifact resource");
    for (int id = -1; id < 3; ++id)
        check(U::IsResourceLeyline(id, definitions) == (id == 2), "Leyline resource");
}
