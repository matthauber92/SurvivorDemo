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
