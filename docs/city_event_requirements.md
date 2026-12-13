# City events and diplomatic history

The [function records](functions/city_event_requirements.tsv) cover eight
requirement types and the city conversion history writer. The supplied
`city_keep_services.rs`, `city_capture_services.rs` and
`found_city_created_callbacks.rs` identify the occupation listeners.
The branches and argument defaults come from the pinned Linux XP2 code.
The direct tests use synthetic state. No engine replay ran.

## Binding

Register each loaded type through `CityEventSignals::Register`. The host
resolves city and alliance interfaces and supplies the TransferType and
OnlyOwnersCity arguments. Use the same player diplomacy sources as the
war rules, including the transfer history for each occupier. Keep the
treaty roster current with the full living player list including minors.

Forward transfer callbacks through `CityEventSignals::Forward`. This also
delivers occupation and destruction to other player requirements. Emit
construction, loyalty, turn, war and peace events on their corresponding
signals. The religion effects callback can use `SetHasCityConvertedBy`
with the owning player's ID, converter's ID and the city's full key.
The writer changes the flag and signals listeners before recording the
incursion and checking the promise. Clearing the flag still sends the event.

## Event filters

* The original owner and transfer type checks use the subject city first.
  A missing city interface permits fallback to the context. A stale one
  yields NeverMet.
* Occupation scans living players and skips the subject. Both ordinary
  occupation and last-city occupation invoke the same receiver.
* A positive liberation count for the owner short-circuits the default
  check. Otherwise the test scans players the owner has met, even when
  OnlyOwnersCity is set. For razing, that argument affects event filtering
  alone. The test always reads the count for the context player.
* War between the two event players or matching city data in an emergency
  suppresses the conversion refresh. Neither suppresses the history write.
