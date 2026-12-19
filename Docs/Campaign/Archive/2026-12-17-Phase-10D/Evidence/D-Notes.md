Archived field report. Full linked evidence lives in Saved/island-graybox/Review/10.D/r1 in the working project.

# 10.D r1 · Southwest forest verification

**All five paths passed in both directions with guidance present.** The saved candidate leaves the walking lines clear. At normal approach headings the trees screen much of the campus, the western window gives a glimpse of the lighthouse and the P02 rock and tree read together. The third-person character can hide a cue aimed at the exact centre of the screen. Keep the low camera position at P02 clear.

Compare the sightlines · Explore all eleven legs · Evidence of reload · Final state · Package hashes · Rollback list

## Reading the gameplay frames

| Question | Observation |
| --- | --- |
| Does the wreck survive the screen? | The road view, P01 reverse, coast return and road finish preserve the aircraft. Its dark underside can blend with the black sky. The distant wing from E565 is already screened by the terrain. |
| What remains of the skyline? | Compare the pre-forest view with the guided view. The clock survives while the central buildings and eastern skyline break up. Guidance intersects four of five fixed north rays. Moving back to the actual camera gives three of five, with the west and clock rays clear. |
| Is the lighthouse still a cue? | It sits right of the pawn in the western approach. From the apron at 0079 guidance screens the direct ray. At P01 both groups leave the centre clear. The ordinary turn and direct look put the pawn over the beacon, as also seen in the baseline turn. |
| Can players still take the early inland line? | Both walks completed. From P04 the edge reads as a broad band. From P01 the flanks narrow relative to open, with a clear centre towards P04. The scenery can change the impression of an opening without restricting movement. |
| Can the return pair be seen? | 0117 shows the rock and tree left of the character, around 36° and 33° left of camera heading. They are also visible from above. 0103 crops the crown. In the aimed uphill look the pawn covers the tree and part of the rock. The pair indicates high ground, without distinguishing the two exits. |

54 paired gameplay frames match by target and resolution with at most 9.44 mm of eye shift, 0.0112° of yaw change and negligible pitch change. 56 unique live captures include the two extra looks. 43 live bearings and 34 fixed bearings test both cover meshes against actual triangles, separately from saved baseline geometry. A feature index of −1 means no intersection in that group. A ray can be outside the picture or hidden by the avatar. The earlier mesh column can name the intended target itself.

**Camera position changes the result.** In the recreated P01 turn and beacon bearing with no pawn, the lighthouse is visible between the trees. Similarly, the P02 tree and boulder remain clear behind the pawn's position. The saved groups are visible and collision-free in PIE. Only guidance differs from Open, so there was one repeat in the higher-cover state. Open has matched captures only. The directed input test cannot establish what a new player will notice, which route they will choose, whether guidance improves navigation or what happens if they walk directly into a proxy.

## P03 study

All 21 camera poses have three lit variants. The capture component excludes both groups for Control, guidance alone for Open, and neither for Guided. All three use the same lens, resolution, lighting and hidden editor guides at each position. Each of eight sea-facing poses has the same three extra frames with a transient cylinder, 2 m across at E385 S1490, bottom 0 and top +6 m. No marker was used during gameplay. It cast no shadow, had no collision and was destroyed in the capture cleanup. No marker was saved.

| Bearing | Changed pixels in each variant | Reading |
| --- | ---: | --- |
| P01 and E685 | 0, 0 | Land hides the marker. |
| E525 fixed | 25 | A four-pixel-high sliver at the lip, easy to miss. |
| E525 gameplay eye | 0 | The sea is clear in 0082, but the actual eye sits back at E529.109. The ground intercepts the line to the top about 20.62 m away. |
| E515 | 173 | The marker emerges, with 23 pixels of changed height. The 0083 ray to the top is clear too. |
| P22 off the walk | 308 | Off-route reference only. |
| P02 fixed and P02 gameplay eye | 1,124 and 1,753 | An exposed but dark shape. A player character could cover the centre of this frame. |

Measured differences count pixels with at least 16 levels of change in one RGB channel inside the projected box plus four pixels. This includes edge and shading effects. The same-session PNGs are byte-identical across control, open and guided at E525, E515, P22, P02 and the two repeated sea eyes, comparing like marker states. Terrain determines this reveal. No vessel crossing or vessel gameplay was tested.

Frame register and capture events record transforms and settings. Fixed captures are darker than PIE. Six positions reuse 10.D camera poses and resolution at a nominal 90° horizontal lens. Their framing differs slightly from gameplay, whose effective FOV was not logged. Compare geometry within each matched set and judge play from the actual lit screenshots. None of 38 available earlier A/C PNGs matched byte for byte across captures. Cross-run pixel differences cannot be attributed solely to cover. The Matched folder contains the validated PNG streams through IEND. Raw exports retain surplus bytes. The earlier unlit study helps identify silhouettes only. No new shadow-pool warning was logged. The previous shadow limitation still applies.

## One continuous guided walk

Walk viewer · Per-tick movement and camera · 130 full-precision arrivals · Target definitions · Times and baseline deltas · Audit

The normal south-pier possession used the single Player Start at E1683.114199 S1660.160, +3.19 m. BP_ThirdPersonCharacter received movement input and controller rotation with the original 6 m/s cap, 35 cm capsule radius, 90 cm half-height and 45 cm step limit. The guided run repeated the 10.B headings and holds, adding two looks within the existing holds at targets 111 and 117. No respawn, repositioning, clock change or second walk. Every hit fell inside its original acceptance circle. The largest pilot arrival error was 0.239669 m.

| Leg | Last target | Horizontal m | Game s | Wall s |
| --- | ---: | ---: | ---: | ---: |
| Shore approach | 77 | 1047.749059 | 177.122464 | 176.734 |
| Apron west | 80 | 130.491447 | 27.388232 | 27.391 |
| Coast down | 89 | 358.290614 | 75.044423 | 75.047 |
| Climb up | 94 | 308.626257 | 60.304505 | 60.297 |
| Escape down | 102 | 239.182417 | 53.563694 | 53.562 |
| Escape up | 110 | 239.115601 | 53.549829 | 53.547 |
| Early east | 111 | 222.915454 | 39.566690 | 39.578 |
| Early west | 112 | 222.652381 | 39.524755 | 39.516 |
| Climb down | 117 | 308.751840 | 60.325741 | 60.328 |
| Coast up | 126 | 358.191683 | 74.998166 | 75.000 |
| Apron east | 129 | 130.424965 | 27.373533 | 27.375 |
| **Pilot only** | | **2518.642659** | **511.639567** | **511.641** |
| **Shore to final arrival** | 129 | **3566.391717** | **688.762031** | **688.375** |

Legs use consecutive end hits, including observation and braking time. The ten pilot legs differ from 10.B by -0.038751 m and -0.065234 game seconds. The final hold and braking added 3.606437 s and 0.064632 m after the last target. These scheduled observations preclude an inference about natural travel speed or player preference.

## Support and camera

- Across 82,513 samples, movement stayed grounded on Peninsula ground. The 2.4 m floor traces agreed with saved triangles within 0.0000043 m. The capsule base sat 0.0190–0.0706 m above those traces. The held pose at P02 shows a raised foot on the slope, also present in 10.B. The floor check measures capsule support. It does not assess individual shoe placement.
- Extrema and 52 transitions include a peak face of 28.29°, a steepest measured one-metre grade magnitude of 25.12% and a largest measured chord turn of 179.96°. Closest horizontal capsule margin to the local ocean mesh was 8.043 m. This geometric distance provides no fall protection.
- No camera probe contact, blocked pawn-centre line or retraction. The spring arm held 4.00 m. Minimum camera height above the terrain was 0.122 m, so the low return still needs clear ground. The overlap sample used a 9 cm sphere while the spring arm uses a 12 cm probe.
- Timing intervals lists 57 rows above 50 ms game, 150 ms wall or 0.30 m of movement. All 57 were stationary, including the 0.4000 game-second startup interval. Largest movement 0.255749 m. Exceptions contains 0 flagged movement or camera rows. The recorder counted 1 stationary shutdown tick outside the CSV. No correction or partial retest was needed.

### Two different clearance limits

**Terrain at P02 is tight.** The supplemental Uphill frame at +8° pitch leaves 0.122454 m vertically and 0.120682 m to the nearest triangle, face 1982. That is just 0.68 mm above the nominal 12 cm radius at this pose. A thin blue wedge appears at lower left in this look, also in the pawn-free view. Exploratory rays using the nominal lens place sea and low land close together here. The lens mismatch prevents exact pixel attribution. No camera collision was observed. This does not establish safe clearance for other pitches, replacement foliage or new ground props.

**Projected forest clearance is larger.** Repeated track against both groups uses all 378 feature envelopes, enclosing every projected vertex with at least 0.2 mm extra radius. The closest pawn centre was 6.124254 m from an envelope, leaving 5.774254 m outside the capsule at the inland gap. The eye and the projected pawn-to-eye segment stayed at least 4.522009 m away near the west apron. Deducting the full 4 m arm, 0.12 m probe, 6 m/s times the preceding game interval and 1 mm rounding allowance from each centre clearance leaves at least 1.953256 m for any yaw along this recorded path. This bounds proximity to the player. The separate bearing tests address distant sightlines.

## Persistence and rollback

Before reopening and after reload show one editor, PID 19460, on Lvl_GrayBox. The reload began with PIE off and zero dirty packages. The inventory preserves all 410 original actors plus the two saved groups. All 33,049 pilot vertices, 63,406 triangle index sets, material assignments, transforms and collision settings matched 10.C. All 327 earlier dynamic mesh collision records matched in play. PIE ended at 00:35:00 EST on 17 December. After capture shows 412 actors, clean packages, no active recorder or captures, unchanged viewport, selection, start and disk state. Editor log includes the actual reload and final MAP CHECK NOTIFYRESULTS with 0 errors and 0 warnings.

Git and package audit shows island-campaign-design at 87d1a3355, 39 untracked campaign tracker files and the same ten untracked pilot packages. Package comparison verified the original 442 hashes against the manifest and verified Phase 08 archive, plus all ten additions against 10.C. Project settings and route study hashes match 10.A. Verification saved no project assets. No Fab work, terrain, start, lighting, buildings or gameplay changed.

Undo.csv matches the approved ten-file list in 10.C. For a later authorized switch to Open, remove only the Guide actor under **10 - Southwest forest pilot**. Full rollback would remove Guide, Common and their folder, then only unreferenced pilot materials after checking their hashes and references. The original 442 are outside the removal list. No rollback was applied. No wider placement or subsequent work began.
