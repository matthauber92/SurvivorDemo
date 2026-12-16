# SurvivorDemo project structure

Unreal's `/Game/` mount maps to `Content/` on disk. The paths in this table are relative to `/Game/Survivor/`. Start in the row for the task.

| Task | Start here |
| --- | --- |
| Armory layout and weapon stations | `Maps/Lvl_Armory`. Inspect placed actors in the World Outliner under `Issue tables` and `Stores`. `Maps/ArmoryMaterials` holds the display palette. |
| Camera zones and indoor play | `Interior/BP_InteriorCameraZone`, `Interior/BP_InteriorSurvivor`, and `Interior/GameModes`. Use `Maps/Lvl_IndoorCameraTest` for the indoor/outdoor transition. |
| Playable guns and ammo | `Items/Definitions/Weapons` and `Items/Definitions/Ammo`. Read a definition's `WorldMesh` to identify its pickup model. Weapon-specific animations and view settings live under `Weapons`. |
| Shot presentation | `Interaction/BP_SurvivorInteractionCharacter.PlayPistolShot` routes the shared flash through `PlayResidentFlash` and local camera shake through `PlayResidentCameraKick`. Resident Horror assets live under `/Game/Fab/ResidentHorrorV1`. `GetShotFX` selects the suppressed Niagara systems. |
| Survival Medical animations | `/Game/Fab/SurvivalMedical_Animations_nikoff` contains the animations, demo assets and `Maps/L_SurvivalMedicalPreview`. |
| Melee weapons | `Weapons/Melee/<weapon>` holds meshes, materials, textures, and animations grouped by action. The gameplay entry point is `Weapons/Melee/BP_SurvivorMeleeCombo`. Common combat Blueprints, animations, audio, and effects live in `Weapons/Melee/Shared`. Item definitions remain in `Items/Definitions/Weapons`. |
| Shotguns and sidearms | `Weapons/Shotguns` groups `Pump`, `Herrington`, and `Shared`. The WK-11 and R08 meshes live in `Weapons/FabHandguns`, with animations under `Weapons/WK11Viper` and `Weapons/R08`. `Weapons/TheHouse` still supplies audio, ammo art, and effects. |
| Attachments, pickups, and inventory | `Items/Attachments` groups parts by slot. Start at `Items/Pickups/BP_ItemPickup`, `Items/Inventory/BP_InventoryComponent`, or `UI/Inventory/Widgets/WBP_Inventory` for collection, storage, or display. HUD assets are in `UI/HUD`. |
| Adding inventory items or changing their appearance | Use the [survivor-inventory-icons skill](Tools/Unreal/skills/survivor-inventory-icons/SKILL.md) to generate each icon with `BP_IconGenerator`, assign `InventoryIcon` on the definition and verify inventory, quick use and drag previews. |
| Player actions | `Interaction/BP_SurvivorInteractionCharacter`, `Interaction/BP_InteractionComponent`, and `Interaction/Doors`. Interaction and slot inputs live in `Interaction/Input`; aim, fire, and reload inputs live in `Combat/Input`. |
| Throwable items | `Items/Definitions/Supplies` holds the definitions. `Items/Throwables` groups pickups and thrown actors under `PipeBomb`, `GlassBottle` and `ChemLight`. These items and the Molotov share the bottle throw in `Items/Inventory/BP_InventoryPlayerController`. Glass impacts call `BP_Zombie.HearGlassBreak`. |
| Zombies | `Zombies` holds the gameplay Blueprints. `Zombies/MetaHumans/Assembled` holds the visible characters. `Zombies/MetaHumans/Armory` holds Ashen retargeting, face animation, and severed parts. |
| Zombie damage, encounter states and recovery | Read the [survivor-zombie-reactions skill](Tools/Unreal/skills/survivor-zombie-reactions/SKILL.md) for the state map, item interactions and multiplayer checks. |

For a known asset, open its package directly. To find a nearby variant, list the mapped folder one level at a time or use a scoped query such as `rg --files Content/Survivor/Weapons/Shotguns -g '*Reload*.uasset'`. For usage questions, inspect hard and soft package referencers in Unreal's Reference Viewer or Asset Registry. Follow redirectors to the current package. Widen the search when the mapped folder and asset references do not answer the question.

Project editor helpers live in `Tools/Unreal`. Look in `Content/Fab` for imported source assets when a live asset points there or the task concerns the source pack. `MigrationStaging` and `Saved` contain historical jobs and local probes with paths from earlier layouts. Scope log searches to `Saved/Logs/SurvivorDemo.log`. Update the relevant path here when moving a documented asset.

## Item attachments

Use dedicated, named sockets on the active character skeletal mesh or skeleton for all held and stowed items. The user wants to edit attachment placement visually in Unreal's mesh/skeleton editor.

Keep placement and orientation in socket transforms. Attach components with Snap to Target; do not override socket placement with item-specific Blueprint relative-location or relative-rotation offsets. Geometry sizing for placeholder meshes may remain separate.

Current character mesh: `/Game/Characters/UEFN_Mannequin/Meshes/SKM_UEFN_Mannequin`.
Current mesh sockets: `PistolGrip_R`, `PistolHolster`, `LongGunGrip_R`, `PrimaryHolster`, `SecondaryHolster`. Add appropriate sockets when introducing additional attached items.
The glass bottle uses `GlassBottleGrip_R` and both chem light colors use `ChemLightGrip_R` on the character and indoor limb meshes.

Do not rerun historical attachment-generation scripts in MigrationStaging without updating them to preserve the current socket-based implementation and the user's socket edits.

## Universal looting

Open `/Game/Survivor/Maps/Lvl_LootingTest` for the cabinet, filing cabinet, chest, and zombie fixtures. Blackpine and the looting test map use `BP_InteriorTestGameMode` with `BP_LootInventoryPlayerController`, a child of the existing inventory controller.

Furniture implements the existing interaction interface through `/Game/Survivor/Looting/Blueprints/BP_LootableActor`. Configure the Lootable component and the source table on its cabinet, filing cabinet, and chest children. Tables live under `/Game/Survivor/Looting/Data/LootTables`. Generation and discovery belong to the server. Search progress is shared by viewers of the same source. Only discovered definitions and quantities replicate.

The owning controller's reliable `ServerRequestLootAction` event takes the expected source, slot and requested quantity. The controller checks the active source and supplies its own pawn and inventory. Nonnegative slots request a stack transfer. Slot -1 requests Loot All, and -2 closes the session. Keep capacity checks and deductions in `BP_LootableComponent` so all transfer paths share them.

`WBP_Inventory` owns LootColumn after Quick Use. Keep it collapsed in normal inventory (1440 design units) and expand to 1888 for loot. Do not mount the retired LootScreen or LootPanel. Use the inventory occupancy, category, stack count, art fit and rarity helpers. Mirror Slot0 canvas anchors, alignment and auto-size flags. A slot retains its index after collection. The outer `WBP_LootSlot` handles pointer input. Keep its decorative button hit-test invisible so it cannot consume double-clicks.

The original paired furniture and character motion assets are under `/Game/Fab/InteractionAnimation`. The drawer, cabinet and military box skeletons include `VB_CharacterLocation`. Survivor retargets live under `/Game/Survivor/Looting/Animations`.

### Loot animation and PIE checks

- Furniture uses an editable InteractionAlignment scene component tagged LootAlignment. Its transform comes from the paired prop clip's VB_CharacterLocation at frame zero, so alignment works before the mesh has evaluated its first pose. Keep the tag and orient the anchor toward the furniture. The floor chest pairs the Low character and object clips.
- BP_LootPerformanceComponent owns the LootSearch warp target, entry, furniture holds and repeating corpse searches. End the search immediately on exit and restore equipment. Body searches follow the pelvis proxy and approach from the player's side. BP_CorpseLootRegistry runs on the authority game mode to discover ordinary zombie subclasses. Only the test level setup uses the LootTestCorpse tag to stage terminal deaths.
- In two-player listen PIE, approach one fixed five-slot filing cabinet on the guest and press E. Check the 4+1 layout, take a revealed slot while the next searches, close with I, and reopen. Compare the host's remaining amounts, then contend for the same stack. Confirm that a partial transfer updates the numeric quantity even when the number of occupied slots stays constant.
- Check each source after discovery finishes. The body search loop should still play. Furniture holds the paired character pose until exit. On damage or bite, verify the widget closes, the prop stays open, the active visual returns to its original socket, and the reaction takes priority. Test normal exit separately. Inspect owner and authority copies of the inventory before and after.

### Loot transfers and recovery

- On Blackpine Parish, verify BP_InteriorTestGameMode and BP_LootInventoryPlayerController on the listen server and the guest. Damage an ordinary walker until death, then use the guest's E prompt to search. Compare both inventories after taking a stack. Close with E and check I and a normal pickup again.
- The controller interprets a positive quantity as a request for up to that many units. With a nonnegative source slot, a negative quantity encodes destination as -1 minus quantity. Backpack locations are 0 through 19, equipment 20 through 23 and Quick Use 50 through 54. Validate these on the authority before collection.
- To deposit, drag a backpack or equipment slot onto a fully searched source with AllowDeposits enabled. The request uses -100 minus the inventory location (0 through 23) and passes the expected layout version as quantity. Reject stale layouts. Keep StoredInstanceIDs, StoredCounts, StoredParts and StoredModes on the server. Verify the same instance ID, stack count, four attachment positions and mode after closing, reopening and equipping into a different slot.
- The source shares discovery among active searchers. Entry weights multiply the item's rarity weight. A disconnected pawn must release its search, and the last departure pauses the elapsed time. CapacityNotice on the owner's session drives the Inventory Full message. Test with twenty occupied locations and a single partial stack, then retry Loot All and verify the excess remains.
- During search, temporarily suppress the public carry pose and stow the visual. Leave the inventory's active instance intact. SyncWeaponPresentation restores the current equipment on exit. Verify the hand pose as well as the montage, since an equipment layer can obscure the arms.

- Enable OverrideTableCounts to use MinimumItemCount and MaximumItemCount on a placed source. Otherwise the selected table supplies the range. Guaranteed items count toward that range. Keep AllowLootRespawn disabled for persistent searches. When enabled, a fully depleted, unattended source can generate fresh concealed contents after RespawnDelaySeconds (default 300). SearchableWhenEmpty controls entry to an empty source.
- The paired low chest clip has a 14 cm offset under the mesh. Preserve the supporting rails and slats or supply an equivalent base. Search loops use baked two-bone arm poses. Inspect the drawer from above on both sides whenever changing the actor or its mesh.
- Move HandTarget relative to HandReference to tune horizontal reach through Motion Warping. Vertical reach follows the baked pose. Set DrawerTravelDistance in cm and DoorRotationLimit and LidOpeningAngle in degrees. AN_LootFurnitureContact synchronizes the paired clip at contact. Secondary viewers face the source from their own positions and do not restart the furniture motion.
- For three-player PIE, have both guests request a concealed slot, then the same revealed stack. Verify only one inventory gains the stack and both clients see the same remaining counts. Close all sessions mid-slot, wait longer than one search interval and reopen. Progress should resume where it stopped. Check Loot All from the second client and verify all three views. Client SlotDefinitions must stay empty.
- For camera regression testing, enter a BP_InteriorCameraZone and search a low drawer. Check the stowed item and held pose, then move to interrupt. Verify the active item returns and leaving the zone restores the outdoor camera.
- Use the interaction component E prompt and the pickup glyph in BP_InteractionHUD. BP_LootSessionComponent.HasFinishedOpening gates inventory and discovery on the visible open pose. OpenPoseSeconds uses the paired prop travel samples at 1.924 s for drawers, 2.47 s for cabinets and 1.866 s for low chests. A normal exit resumes the character montage into the same 0.12 second blend as corpse exit and restores controls immediately. Damage skips recovery. Keep FurnitureOpened persistent. Interrupt a fresh opening with damage, wait past the clip and check for a late popup. Reacquire the open prop and verify the search goes directly to the held pose without rerolling.
- Ignore the Camera trace channel on animated furniture at BeginPlay, including placed instances. Drawer_01 can otherwise collapse the shoulder boom. BodyInteraction should block Visibility for the E trace with overlap events off. Verify third person before, during and after searching, then repeat from inside an indoor camera zone. Keep camera mode changes unrelated to looting intact.
- In WBP_Inventory, check manual placement against a partially filled matching stack. Only an explicit compatible stack may merge. WBP_Inventory and BP_LootableComponent share TargetStackAmount for the blue frame and server validation. Destinations 24–43 request a merge into backpack cells 0–19. Fill only the chosen stack and leave excess at the original loot index. Reject full, mismatched and unique targets. Destinations 0–19 require free cells, including generic backpack drops. A free target should show a full blue frame, clear on release and receive its own stack. Loot All merges where possible and disables when no discovered unit fits. Compare SlotOrder and Quantities on both peers. Keep Loot All below the grid. Verify that emptied slots retain their indices without a progress ring. Only a zero-slot initial roll gets the four-cell fallback.

### Downed player backpacks

Hold E to revive as usual. L searches the nearby rescue candidate's backpack. BP_InteractionHUD draws both actions. BP_LootInventoryPlayerController binds L and sends the candidate through ServerRequestLootAction with slot -3. The server resolves FindRescuePatient again and creates an owner-only BP_DownedPack for this session. The header uses the patient's PlayerState name, abbreviating long names in the middle and falling back to Player Pack. HideLootColumn clears the header.

BP_LootableComponent.ReadPlayerPack snapshots backpack locations, quantities and instance records from the patient's controller. Equipped and Quick Use slots stay with the patient. Deposits are disabled. PackStillValid checks the rescue state, candidate, range, controller, layout version and live slot identities before transfers. After a successful inventory add, ApplyStoredInstance calls DebitPlayerPack synchronously and restores the transferred instance. A competing layout change invalidates the old view. Reopening creates a fresh view of the remaining inventory.

For two-player PIE, down each player in turn and compare the header with the downed player's name. Test an occupied drop, a partial transfer and Loot All. Compare both inventories and unique IDs. Starting a revive must close the search, reject stale transfer requests and leave E available for rescue. Check the same cancellation when leaving range.
