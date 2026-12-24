# City events and diplomatic history

The [function records](functions/city_event_requirements.tsv) cover eight
requirement types and the city conversion history writer.
The branches and argument defaults come from the pinned Linux XP2 code.

## Game state

Emit
construction, loyalty, turn, war and peace events on their corresponding
signals. The religion effects callback can use `SetHasCityConvertedBy`
with the owning player's ID, converter's ID and the city's full key.
The writer changes the flag and signals listeners before recording the
incursion and checking the promise. Clearing the flag still sends the event.

## Event filters

* A missing city interface permits fallback to the context. A stale one
  yields NeverMet.
* Occupation scans living players and skips the subject. Both ordinary
  occupation and last-city occupation invoke the same receiver.
* For razing, that argument affects event filtering
  alone.
* War between the two event players or matching city data in an emergency
  suppresses the conversion refresh. Neither suppresses the history write.
