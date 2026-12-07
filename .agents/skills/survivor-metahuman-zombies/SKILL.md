---
name: survivor-metahuman-zombies
description: Create and update SurvivorDemo MetaHuman zombies, including wardrobe fit, soldier-style infection art, Behavior Court placement, and variant-specific pursuit, bites, and dismemberment.
---

# MetaHuman zombie variants

## Place assets in the project folders

Paths here are relative to `/Game/Survivor/`. Use the same roster name across the gameplay Blueprint, assembly folder, and Court Blueprint so they can be found together.

| Asset | Location |
| --- | --- |
| Gameplay enemy | `Zombies/BP_<Name>` |
| Visible character | `Zombies/MetaHumans/Assembled/<Name>/BP_<Name>` alongside its generated assembly assets |
| Behavior Court test enemy | `Maps/BehaviorCourt/BP_Court<Name>`, placed in `Maps/Lvl_Armory` |
| Character authoring assets and bespoke parts | Follow the character's existing folder under `Zombies/MetaHumans/Roster/`. Patients share `PatientWard`, with skin and hair in their respective folders and detached parts in `PatientWard/Parts/<Name>/`. |
| Shared outfits and infection materials | Use the matching roster collection, such as `SoldierWardrobe`, `OfficeRunnerWardrobe`, `MedicalWardrobe`, or `ConstructionCrew`. |
| Segmented limbs and socket art | `Zombies/Parts/Sections/`. Filter by roster name, side, and segment, then confirm the assigned class on the gameplay Blueprint. |
| Chest wounds | `Zombies/FX/Chest/` for wound and debris Blueprints and meshes, with wound-specific material variants in `Zombies/FX/Chest/Materials/`. |

## Choose the gameplay parent

Open the placed actor in the Armory and inspect both its gameplay parent and its skin child actor. A Court Blueprint can inherit another Court class and select its skin independently. The package path distinguishes a gameplay Blueprint from an assembled skin with the same asset name.

The reference enemy is `/Game/Survivor/Zombies/BP_AshenWalker`, a child of `BP_Zombie`. The similarly named Blueprint under `MetaHumans/Assembled/AshenWalker` is the visible character. Place the gameplay enemy in the level. Its capsule, AI, hit detection, damage and bite pairing come from the gameplay hierarchy.

For an Ashen-like variant, derive a gameplay Blueprint from the Ashen enemy and give its skin child actor the new assembled character class. This also inherits Ashen's spawn override, severed parts and weapon reactions. Review those defaults before using the variant. For a different encounter, derive from `BP_Zombie` and bring over the presentation features that fit. Use their full package paths when assigning the gameplay and skin classes.

Start gameplay tuning in the variant's Class Defaults. Useful inherited controls include `SightRange`, `MeleeReach`, `FastChaseSpeed`, `RiseScreamChance` and the arm and leg sever thresholds. Trace the function that consumes a setting, since some values only apply to particular states. A new attack or state needs gameplay logic, animation and timing. Keep damage and bite contact authoritative and drive visuals from the state the clients receive.

## Assemble and wire the skin

1. Create a separately named MetaHuman Character and assembly destination. Ashen's authoring source is `/Game/Survivor/Zombies/MetaHumans/MHC_AshenWalker`. Give the new character its own materials or wardrobe assets for edits that should apply only to it.
2. Ashen used a joints-only rig, 2K face and body texture sources, and UE Optimized Medium assembly. Check both texture completions independently and save the rigged source. Save the generated assembly assets as well. For scripted requests in an open editor, use the character's asset editor. A stale script-owned edit registration previously prevented Creator from reopening a valid asset.
3. Attach the assembled skin child actor to the enemy's inherited character mesh. Hide that driver mesh without propagating visibility to its children and use **Always Tick Pose and Refresh Bones**. On a compatible MetaHuman body, assign `ABP_AshenEnemyMotion` from `/Game/Survivor/Zombies/MetaHumans/Armory`. It retargets the parent mesh with `RTG_EnemyToAshen`. Preserve the assembly's clothing pose following, face post-process rig and groom bindings.
4. For Ashen's expressions and modular limb visibility, add `BP_ZombieSkinBehavior` to the visual actor. Tag its face skeletal mesh component `ZombieFace` and assign `ABP_ZombieFace`. These assets are in the same Armory folder. The component reads its parent enemy's state, limb flags and bite timing. The face graph combines body motion with the expression clips. Check these assignments after regenerating an assembly.

## Fit wardrobe and infection art

Resolve the requested characters from the placed gameplay actors and their visible skin child actors. The original Office Walker has its own assembly alongside the named office staff. Read outfit choices from the character brief or confirmed roster. Inspect the actual body mesh and component material overrides before authoring. Dr. Chen and Dr. Mercer, for example, use a shared body mesh fitted to their uniforms and can still use individual skin materials.

Fit shoes around each foot in its reference pose, then inspect the heel, toe and ankle through a stride. For collared shirts, check the collar against the posed neck and give raised details such as ties thickness and clearance. Inspect the silhouette at gameplay distance and the material sections after changing clothing LODs.

For the soldier-style infection, preserve each character's complexion and UVs. Start from a saved baseline so retries do not compound the effect. The current medium assemblies use face base-color maps for LOD3 and LOD5–7, a body base-color map, and separate left and right iris and sclera maps. Bake mottling and branching dark veins into the active face and body maps and bind the eye maps to the rendered eye materials. Preserve other skin channels and any existing virtual texture settings.

For raised spores, sample the cheek from the character's face mesh and the hand from the visible body mesh in the reference pose. The soldier materials are under `MetaHumans/Roster/SoldierWardrobe` and use `M_SiteSporeRoot`, `M_SiteSporeRim`, and `M_SiteSporePore`. For separate static clusters, convert vertices into the attachment bone's local frame and attach to the visible body's `head` and corresponding `hand_l` or `hand_r` with snap-to-target transforms. The local jobs under `Saved/WalkerInfection`, when available, illustrate the bake, mesh fitting, and placed-actor checks. Their target lists belong to that batch.

## Match dismemberment to the variant

`ProcessSeverHit` handles damage and chooses detached actor classes. The skin component hides corresponding MetaHuman bones across the body and clothing. Assign the variant's detached actor classes in its defaults. A distinct body, face or outfit needs matching drop geometry. Ashen's examples are in `MetaHumans/Armory/Parts`.

Build arm and leg pieces from the assembled skin and the wardrobe layers covering that limb. Preserve UVs and materials, align wardrobe bind poses, and express the mesh in the spawn joint's local frame. For faces, read the actual LOD section-to-material mapping before cutting. Keep face skin, eyes, teeth and hair on their exterior sections. Ashen uses `/Game/Survivor/Zombies/Materials/Skin/MI_ZombieSkin_Inst` on the newly exposed surfaces. Give falling pieces simple physics collision.

The base `TrySkinHeadReaction` returns false to continue the ordinary sever path. Ashen overrides it with its own weapon routing, eight fragment classes, blood effects and retained facial cavity. Returning true takes the existing head-loss path. A child can override this hook for another reaction. Ashen's weapon odds, cavity mesh, fragment meshes and expression clip choices currently live in Blueprints. Inheriting them also inherits their specific art.

## Check chest wounds on a new outfit

Inspect the material slots used by the posed torso, including the face mesh below the collar, vest panels, and lapels. A blazer can use the trousers' wool material on its chest. Pair each new torso material with its masked counterpart in the matching entries of `BaseTorsoMaterials` and `OpenTorsoMaterials` on `BP_ChestWound`. Enable masked blend mode explicitly on wound material instances.

In Armory Play-in-Editor, use the shotgun pellet trace on the clothed character with a contrasting background. On a through-wound, confirm the background is visible between the tissue and bone as the character moves. A registered hit alone cannot show whether an inner layer still covers the opening.

## Verify in the Armory

For a roster appearance change, inspect the exact placed Behavior Court class and its skin child in `Lvl_Armory`. A child actor template serialized in the level can retain an old outfit or an empty spore mesh after its Blueprint compiles. If an instance is stale, repair the affected template and placed actor while preserving other overrides. Save and reload the level, then verify the active face and body materials, growth meshes, and attachment bones in Play-in-Editor. A close-up from the placed actor also reveals clipping and growths hidden by hair or clothing.

For a new skin, check the hidden driver, visible outfit and moving retargeted body in Play-in-Editor. Bring the player into pursuit and a paired bite. Observe the jaw holding open through the reach and closing on the bite impact. For severing, verify both the missing limb across visible layers and the identity, materials and physics of the spawned piece. For a retained wound, inspect it on the moving corpse. Repeat a hit to check for duplicate effects. When editing a shared hook, also test an ordinary zombie.

The `Saved/Ashen*.py` files, when present, are local authoring and test history. Several target Ashen by literal asset paths or graph node IDs. Inspect the current Blueprint and adapt the operation to the new variant before using those files.
