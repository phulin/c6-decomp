#pragma once
#include "GameCore/Definition/EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"
namespace GameCore::Definition {
inline const char * EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Discussions as T1 "
           "inner join Emergencies_XP2 as T2 on T2.EmergencyType = T1.EmergencyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder::AssignProperty(EmergencyAlliance_XP2 * emergencyAlliance_XP2, DiscussionReferenceCollection && discussionCollectionReference) {
    emergencyAlliance_XP2->SetDiscussionCollectionReference(std::move(discussionCollectionReference));
}
}
