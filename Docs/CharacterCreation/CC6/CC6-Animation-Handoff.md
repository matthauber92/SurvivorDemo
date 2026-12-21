# Start with the playable mannequin

The lab spawns the Blackpine player. The female and male MetaHumans are full-size references. Your first task is to compare the same idle and walk on both bodies before wiring either one into gameplay.

**/Game/Survivor/CharacterCreation/CC6/Maps/Lvl_CC6_AnimationLab**

![Female and male references in the animation lab](Captures/References.png)

*The CC.6 reference wall in Unreal. A and B are assembled at native scale. See the reference poses for joint heights.*

### Open a test copy

1. **Get the character branch**  Use a clean copy of SurvivorDemo with Git LFS installed. Fetch origin, switch to character-creation and update it to the latest remote commit. Commit 6bf9e4e1a introduced the lab and both MetaHumans.

2. **Fetch the Unreal assets**  With Unreal closed, run git lfs pull from the project root. Open SurvivorDemo.uproject in UE 5.8. If a mesh is missing, check the paths and SHA-256 values in [Lab-Packages.csv](Lab-Packages.csv) before saving changes.

3. **Play the control, then branch off**  Open the level above. Press Play from Player Start. Focus the viewport. A click can fire the equipped pistol. Tap W to check movement and I to toggle inventory. Record the control run. Duplicate the level and create your test assets in a separate folder before changing the pawn or its game mode.

### What to send back

Return [Animation-Test-Log.csv](Animation-Test-Log.csv) with a front and side clip for each body, plus the first frame of any failure. Include the test build, camera, gear and root settings. Mark tests you cannot run as blocked and say what is missing.

## Record the control run

Start in Play In Editor at the default Player Start. Use the same camera, speed, gear and route on each candidate copy. Record the playing pawn in the clip title.

The lab uses a 1 m grid. Face +X from the start. The female is on the left and the male is on the right. The left lane has the slalom and camera passage. The right lane has the stairs, deck, ramp and gates.

![Overview of the floor plan and test lanes](Captures/Course.png)

### Run the same three passes

1. **Center lane**  Begin at the 8 m mark. Walk forward, stop, then turn around and return to 20 m. Sprint back, strafe both ways and stop short of the display. Check both feet at contact.

2. **Footwork and clearance**  From the 20 m end on the right, climb six 15 cm steps and cross the 90 cm deck. Descend the 1 in 4 ramp. Walk, then crouch through the 140 × 215 and 95 × 190 cm frames. Reverse the route.

3. **Turns and camera**  From the far end on the left, weave through all three blocks. Enter the covered passage, pause and look around. Exit through the other end, then repeat in reverse. Check camera recovery, arms, head visibility and gear.

### Check the male at the narrow gate

The male mesh spans about 189.8 cm without hair. The 190 cm gate leaves almost no room for hair or head movement, even though the 172 cm capsule passes. Film a side view in both directions. Keep the baseline capsule while diagnosing any clipping.

### Working copies

Use a child of BP_InteriorTestGameMode in your duplicate map. Set its default pawn to your test child of BP_InteriorSurvivor. Keep the production levels and the original CC.6 map on their existing classes.

## Compare one clip at a time

Keep the UEFN pawn as the control. Start with an offline preview for each body. Use the same clip, root settings and camera angle for both.

### Find the three meshes

**/Game/Characters/UEFN_Mannequin/Meshes/SKM_UEFN_Mannequin**

Under /Game/Survivor/CharacterCreation/CC4/Assembled, follow the folders below. Each actor Blueprint sits beside its Body folder. Both body skeletons are named metahuman_base_skel, but their asset paths differ. Verify the full path when selecting a target.

| Target | Blueprint under Assembled | Body mesh inside Body |
|---|---|---|
| Female | Female/MHC_CC4_Female/BP_MHC_CC4_Female | SKM_MHC_CC4_Female_BodyMesh |
| Male | Male/MHC_CC4_Male/BP_MHC_CC4_Male | SKM_MHC_CC4_Male_BodyMesh |

### Compare the reference poses

| Mesh-space measurement | UEFN | Female | Male |
|---|---|---|---|
| Reference bones | 93 | 342 | 342 |
| Mesh span without hair (cm) | 165.57 | 179.72 | 189.80 |
| Pelvis Z (cm) | 93.12 | 97.20 | 102.49 |
| Head joint Z (cm) | 152.03 | 162.24 | 172.62 |
| Left foot Z (cm) | 9.44 | 8.63 | 9.03 |
| Right hand Z (cm) | 102.69 | 105.50 | 111.74 |

Spans use the lowest body and highest head vertices. Both targets share 78 source bone names and parents. Check the 15 missing names in [Bone-Crosswalk.csv](Bone-Crosswalk.csv) before setting hand or foot goals.

### First retarget preview

1. **Set the source and target**  Use SK_UEFN_Mannequin as the source. Use IK rigs and a retargeter for each body. Start at the pelvis. Check spine, neck, limbs, clavicles and fingers. Match the reference pose and arm angle before judging wrists.

2. **Check an idle and a walk**  Under /Game/Characters/UEFN_Mannequin/Animations, preview Idle/M_Neutral_Stand_Idle_Loop (10 s), then Walk/M_Neutral_Walk_Loop_F (4 s). Both use rate 1, root motion enabled, reference-pose root lock and forced root lock.

3. **Decide whether to proceed**  Watch two loops. Stop if the feet slide, the root moves twice, or the pelvis jumps at the seam. Save a side view and a front view. Only move to the pawn copy once both clips pass on that body.

## Keep equipment on the mannequin

For the first playable prototype, keep the original pawn mesh driving motion, sockets and inventory. Test a retargeted visible body in a private pawn copy. The lab does not perform the retarget.

### What a direct mesh swap would lose

The UEFN player exposes 148 named sockets. The mesh owns 143 and the skeleton owns five. Neither MetaHuman body exposes any of them. Of those 148 sockets, 29 also depend on parent bones missing from both bodies.

| What to check | Current parent or component | First check on the copy |
|---|---|---|
| PistolGrip_R and LongGunGrip_R | hand_r | Start with the WK-11. Check the grip in idle, aim and reload. Watch the support hand during the bolt or magazine action. |
| PistolHolster | pelvis | Check the draw and return path while standing and crouched. |
| RiflePrimaryHolster and RifleSecondaryHolster | spine_03 | Check both lanes with and without a pack. Keep weapon-specific socket names. |
| Missing parents for 29 sockets | weapon_l (17), weapon_r (4), ik_hand_r (6), prop_01 (1) and VB hand_r_prop_01 (1) | Keep these on the source. Check AR4DrawSupportWrist and Kar98ActionGrip_R before attempting custom targets. |
| Thrown items | SKM_IndoorRifleLimbs shares nine sockets with the player. | Test GlassBottleGrip_R and ChemLightGrip_R in both views. Check each light color. |

Use [Socket-Crosswalk.csv](Socket-Crosswalk.csv) to look up parent bones and transforms. If you author sockets later, use editable named sockets on a duplicate and Snap to Target. Check placement visually before accepting source transforms. Keep item offsets out of new Blueprint logic.

### Backpack and clothing

MountBackpack attaches WornBackpack to the player mesh with no named socket. ABP_WornBackpack drives the pack. FlashlightBeam lives on the pack. Compare the bare back, Daypack and a larger pack. [Pack-Stow-Reference.csv](Pack-Stow-Reference.csv) preserves the existing array order for FitStowedVisual.

Use the assembled skeletal outfit for movement. Keep the face, outfit, hair and LODSync together. The CC.5 jackets and fitted collar bands are rigid menu pieces. A wearable jacket needs skin weights and deformation tests at the shoulders, neck and elbows.

### Before hiding the source

Verify the original mesh still evaluates and refreshes its pose when hidden. Check the retargeted mesh and held items together. If the target freezes or gear lags, show the source and compare both poses on the same frame.

For a reach test, compare one standing drawer and one low chest on a gameplay test copy. Keep the LootAlignment anchor and paired animation timing unchanged. Capture hand contact at the first mismatched frame.

## Use the lab baseline for comparison

The current playable character passed these checks. Retargeted locomotion, equipment alignment, camera occlusion and animation performance on both MetaHumans still require a partner test.

![The Blackpine player and the two rigs](Captures/Player.png)

*Play In Editor at the 6 m camera mark. The mannequin is under player control. The two reference actors are stationary.*

### Live player settings

| System | What the lab recorded |
|---|---|
| Character | BP_InteriorSurvivor with SandboxCharacter_CMC_ABP and BP_LootInventoryPlayerController. Capsule radius 30 cm, half-height 86 cm, crouched half-height 60 cm. |
| Movement | At spawn the walk cap was 200 cm/s, versus the class default of 500. The scripted lane run settled at 150 cm/s. Preserve the current movement logic. |
| Camera | At spawn, the camera was 185 cm back, 65 cm right and 45 cm above the capsule center. Field of view changed from 70° to 88° indoors and back to 70° outside. |
| Course | Scripted movement on the real pawn passed the steps, ramp, both gates, straight, slalom and indoor entry and exit. Each lane started separately. A focused keyboard retry verified a W tap and the inventory toggle. |

### Both references visible at 1939 × 863

| Camera mark | Body / face LOD | Hair LOD | Mean FPS | 95th percentile | Longest frame |
|---|---|---|---|---|---|
| 3 m | 0 / 0 | 1 | 116.87 | 9.90 ms | 11.74 ms |
| 6 m | 1 / 1 | 3 | 117.61 | 10.18 ms | 11.58 ms |
| 10 m | 2 / 2 | 5 | 118.34 | 9.28 ms | 37.81 ms |
| 20 m | 3 / 3 | 7 | 118.69 | 9.82 ms | 10.90 ms |

Each sample spans 480 game-frame intervals after settling. LOD values are the reported sync levels. Both bodies stepped through the same levels. Recheck the 10 m hitch in motion before attributing it to a model. These are editor measurements.

At project load, A_W_Herrington_11-87_Idle reported a 2 vs 3 key mismatch. Verify the original clip before investigating a shotgun-specific failure.
